#include <stdio.h>
#include <stdlib.h>

#include "pokelista.h"

int pokelistaInicializar(Pokelista *pl, int capacidade)
{
    pl->tamanho = 0;
    pl->capacidade = 0;

    // calloc e nao malloc(capacidade * tamanho): no gcc de 32 bits a multiplicacao pode estourar com capacidade enorme, e o calloc confere isso e devolve NULL
    pl->itens = (Pokemon *) calloc(capacidade, sizeof(Pokemon));

    // calloc(0, ...) pode devolver NULL sem faltar memoria, entao com capacidade 0 o NULL nao e erro
    if (pl->itens == NULL && capacidade > 0) {
        return 0;
    }

    pl->capacidade = capacidade;

    return 1;
}

int pokelistaInserir(Pokelista *pl, const Pokemon *p)
{
    // o vetor tem tamanho fixo: com ele cheio nao ha onde guardar mais um
    if (pl->tamanho == pl->capacidade) {
        return 0;
    }

    // a lista vetorial insere no fim, na primeira posicao livre, que e a de indice tamanho
    pl->itens[pl->tamanho] = *p;
    pl->tamanho++;

    return 1;
}

Pokemon *pokelistaGetPokemon(const Pokelista *pl, int i)
{
    return &pl->itens[i];
}

void pokelistaSetPokemon(Pokelista *pl, int i, const Pokemon *p)
{
    // copia a struct inteira: e isto que a ordenacao conta como uma movimentacao
    pl->itens[i] = *p;
}

int pokelistaGetTamanho(const Pokelista *pl)
{
    return pl->tamanho;
}

int pokelistaVazia(const Pokelista *pl)
{
    return pl->tamanho == 0;
}

void pokelistaImprimir(const Pokelista *pl, FILE *saida)
{
    int i;

    if (pokelistaVazia(pl)) {
        fprintf(saida, "(nenhum Pokemon na lista)\n");
        return;
    }

    for (i = 0; i < pl->tamanho; i++) {
        pokemonImprimir(&pl->itens[i], saida);
    }
}

void pokelistaLiberar(Pokelista *pl)
{
    // free(NULL) nao faz nada, entao vale ate para a lista que nao chegou a ser criada
    free(pl->itens);

    // anula o apontador: um uso acidental depois disto falha de imediato
    pl->itens = NULL;
    pl->tamanho = 0;
    pl->capacidade = 0;
}
