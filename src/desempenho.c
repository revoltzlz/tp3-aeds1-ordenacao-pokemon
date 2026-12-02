#include <stdio.h>

#include "desempenho.h"

void desempenhoInicializar(Desempenho *d)
{
    desempenhoSetComparacoes(d, 0);
    desempenhoSetMovimentacoes(d, 0);
    desempenhoSetSegundos(d, 0.0);
}

void desempenhoSetComparacoes(Desempenho *d, int comparacoes)
{
    d->comparacoes = comparacoes;
}

void desempenhoSetMovimentacoes(Desempenho *d, int movimentacoes)
{
    d->movimentacoes = movimentacoes;
}

void desempenhoSetSegundos(Desempenho *d, double segundos)
{
    d->segundos = segundos;
}

int desempenhoGetComparacoes(Desempenho *d)
{
    return d->comparacoes;
}

int desempenhoGetMovimentacoes(Desempenho *d)
{
    return d->movimentacoes;
}

double desempenhoGetSegundos(Desempenho *d)
{
    return d->segundos;
}

void desempenhoContaComparacoes(Desempenho *d, int quantidade)
{
    d->comparacoes += quantidade;
}

void desempenhoContaMovimentacoes(Desempenho *d, int quantidade)
{
    d->movimentacoes += quantidade;
}

void desempenhoImprimir(Desempenho *d, char *algoritmo)
{
    printf("--- %s ---\n", algoritmo);
    printf("Comparacoes:    %d\n", desempenhoGetComparacoes(d));
    printf("Movimentacoes:  %d\n", desempenhoGetMovimentacoes(d));
    printf("Tempo:          %.5f segundos\n", desempenhoGetSegundos(d));
}
