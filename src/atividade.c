#include "atividade.h"
#include "fila.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_CARACTERES 100

typedef struct Atividade{
    int codigo;
    char titulo[MAX_CARACTERES];
    int capacidade;
    int qntInscritos;
    int qntEspera;
    // tipos opacos
    ListaPtr lista; 
    FilaPtr fila;
}Atividade;

AtividadePtr criarAtividade(int codigo, int capacidade, const char *nome){
    AtividadePtr atividade = malloc(sizeof(Atividade));

    if(atividade == NULL){
        return NULL;
    }
    
    atividade->codigo = codigo;
    atividade->capacidade = capacidade;
    atividade->qntEspera = 0;
    atividade->qntInscritos = 0;
    snprintf(atividade->titulo, MAX_CARACTERES, "%s", nome); 
    atividade->lista = criarLista();
     if (atividade->lista == NULL)
    {
        free(atividade);
        return NULL;
    }
    atividade->fila = criarFila();
    if (atividade->fila == NULL)
    {
        destruirLista(atividade->lista);
        free(atividade);
        return NULL;
    }

    return atividade;
}

EstudantePtr buscarEstudanteEmAtividade(AtividadePtr atividade, const int matricula){
    if (atividade == NULL)
        return NULL;
    EstudantePtr estudanteLista = buscarEstudanteEmLista(atividade->lista, matricula);
    if(estudanteLista != NULL) return estudanteLista;
    
    return buscarEstudanteEmFila(atividade->fila, matricula);
}

int removerEstudanteAtividade(AtividadePtr atividade, const int matricula){
    if (atividade == NULL)
        return NULL;

    if (removerInscritoLista(atividade->lista, matricula))
    {
        atividade->qntInscritos--;
        return 1;
    }

    if (removerEsperaFila(atividade->fila, matricula))
    {
        atividade->qntEspera--;
        return 2;
    }

    return 0;
}

int promoverFilaEspera(AtividadePtr atividade, EstudantePtr *promovido)
{
    if (atividade == NULL || promovido == NULL)
        return 0;

    *promovido = NULL;

    EstudantePtr estudante = consultarPrimeiro(atividade->fila);
    EstudantePtr removido;

    if (estudante == NULL)
        return 0;

    if (atividade->qntInscritos >= atividade->capacidade)
        return 0;

    if (!inserirNoFinal(atividade->lista, estudante))
        return 0;

    // A fila não está vazia, portanto a remoção terá sucesso.
    removerFila(atividade->fila, &removido);

    atividade->qntInscritos++;
    atividade->qntEspera--;

    *promovido = estudante;

    return 1;
}

void imprimirDados(AtividadePtr atividade){
    printf("ATIVIDADE %d %s %d %d %d\n", 
    atividade->codigo,atividade->titulo, atividade->capacidade, 
    atividade->qntInscritos, atividade->qntEspera);
}

void imprimirRelatorio(AtividadePtr atividade){
    printf("RESUMO %d %d %d %d\n", 
    atividade->codigo, atividade->capacidade, 
    atividade->qntInscritos, atividade->qntEspera);
}

int inscreverEstudante(AtividadePtr atividade, EstudantePtr estudante){
    if(atividade == NULL) return -1;

    // Chamar inscrição em fila
    if(atividade->qntInscritos >= atividade->capacidade){
        int resultado = inserirFila(atividade->fila, estudante);
        if(resultado == 1) atividade->qntEspera+=resultado;
        else return 0;
        return 2;
    }

    int resultado = inserirNoFinal(atividade->lista, estudante);
    if(resultado) atividade->qntInscritos++;
    return resultado;
}

int aumentarCapacidade(AtividadePtr atividade, const int incremento){
    if (atividade == NULL) return 0;
    atividade->capacidade += incremento;
    return 1;
}

void destruirAtividade(AtividadePtr atividade){
    if(atividade != NULL){
        destruirLista(&atividade->lista);
        destruirFila(atividade->fila);
        free(atividade);
        atividade = NULL;
    }
}

int getCodigo(AtividadePtr atividade){
    return atividade->codigo;
}

int getCapacidade(AtividadePtr atividade){
    return atividade->capacidade;
}

int getInscritos(AtividadePtr atividade){
    return atividade->qntInscritos;
}

int getQntEspera(AtividadePtr atividade){
    return atividade->qntEspera;
}

ListaPtr getLista(AtividadePtr atividade){
    return atividade->lista;
}

FilaPtr getFila(AtividadePtr atividade){
    return atividade->fila;
}
