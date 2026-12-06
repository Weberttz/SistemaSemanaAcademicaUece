#include "../include/lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARACTERES 100

typedef struct No
{
    EstudantePtr estudante;
    struct No *prox;
} No;

typedef struct ListaInscritos
{
    No *inicio;
    No *fim;
} ListaInscritos;

static int inicializarLista(ListaPtr l);

EstudantePtr buscarEstudanteEmLista(ListaPtr l, int matricula)
{
    No *aux = l->inicio;

    while (aux != NULL)
    {
        if (getMatricula(aux->estudante) == matricula)
            return aux->estudante;
        aux = aux->prox;
    }

    return NULL;
}

ListaPtr criarLista()
{
    ListaPtr l = malloc(sizeof(ListaInscritos));
    if (l != NULL)
    {
        inicializarLista(l);
    }
    return l;
}

static int inicializarLista(ListaPtr l)
{
    l->inicio = NULL;
    l->fim = NULL;
    return 1;
}

static int listaVazia(ListaPtr l)
{
    return (l->inicio == NULL) ? 1 : 0;
}

int inserirNoFinal(ListaPtr l, EstudantePtr estudante)
{
    if (l == NULL || estudante == NULL)
        return 0;
    No *novo = malloc(sizeof(No));
    if (novo == NULL)
    {
        return 0;
    }

    novo->estudante = estudante;
    if (novo->estudante == NULL)
        return 0;
    novo->prox = NULL;

    if (listaVazia(l))
    {
        l->inicio = novo;
        l->fim = novo;
        return 1;
    }

    l->fim->prox = novo;
    l->fim = novo;
    return 1;
}

void imprimirLista(ListaPtr l)
{
    No *aux = l->inicio;

    if (listaVazia(l))
        return;

    EstudantePtr estudante;
    while (aux != NULL)
    {
        estudante = aux->estudante;
        printf("%d ", getMatricula(estudante));
        aux = aux->prox;
    }
}

int removerInscritoLista(ListaPtr l, const int matricula)
{
    if (l == NULL)
        return 0;

    No *atual = l->inicio;
    No *anterior = NULL;

    while (atual != NULL)
    {
        if (getMatricula(atual->estudante) == matricula)
            break;

        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL)
        return 0;

    // Remoção do início
    if (anterior == NULL)
        l->inicio = atual->prox;
    else
        anterior->prox = atual->prox;

    // Remoção do último nó
    if (atual == l->fim)
        l->fim = anterior;

    free(atual->estudante);
    free(atual);

    return 1;
}

static int deletarTudoLista(ListaPtr l)
{
    No *aux = l->inicio;

    if (listaVazia(l))
        return 0;

    while (aux != NULL)
    {
        l->inicio = aux->prox;
        free(aux->estudante);
        free(aux);
        aux = l->inicio;
    }

    l->inicio = NULL;
    l->fim = NULL;

    return 1;
}

void destruirLista(ListaPtr *l)
{
    if (l == NULL || *l == NULL)
        return;
    deletarTudoLista(*l);
    free(*l);
    *l = NULL;
}