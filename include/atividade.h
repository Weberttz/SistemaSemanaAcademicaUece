#ifndef ATIVIDADE_H
#define ATIVIDADE_H

#include "lista.h"
#include "fila.h"

typedef struct Atividade *AtividadePtr;

// Função que aloca memória para uma atividade
AtividadePtr criarAtividade(int codigo, int capacidade, const char *nome);

void imprimirDados(AtividadePtr atividade);
void imprimirRelatorio(AtividadePtr atividade);

int inscreverEstudante(AtividadePtr atividade, EstudantePtr estudante);
EstudantePtr buscarEstudanteEmAtividade(AtividadePtr atividade, const int matricula);
int promoverFilaEspera(AtividadePtr atividade, EstudantePtr *promovido);
int removerEstudanteAtividade(AtividadePtr atividade, const int matricula);

int aumentarCapacidade(AtividadePtr atividade, const int incremento);

// Libera memória de atividade
void destruirAtividade(AtividadePtr atividade);

// Getters
int getCodigo(AtividadePtr atividade);
int getCapacidade(AtividadePtr atividade);
int getQntEspera(AtividadePtr atividade);
int getInscritos(AtividadePtr Atividade);
ListaPtr getLista(AtividadePtr atividade);
FilaPtr getFila(AtividadePtr atividade);

#endif