#ifndef DESEMPENHO_H
#define DESEMPENHO_H

// desempenho: as metricas de uma execucao de um algoritmo de ordenacao

typedef struct {
    int comparacoes;
    int movimentacoes;
    double segundos;
} Desempenho;

// zera as comparacoes, as movimentacoes e o tempo
void desempenhoInicializar(Desempenho *d);

// atribui o numero de comparacoes
void desempenhoSetComparacoes(Desempenho *d, int comparacoes);

// atribui o numero de movimentacoes
void desempenhoSetMovimentacoes(Desempenho *d, int movimentacoes);

// atribui o tempo da ordenacao, em segundos
void desempenhoSetSegundos(Desempenho *d, double segundos);

// devolve o numero de comparacoes
int desempenhoGetComparacoes(Desempenho *d);

// devolve o numero de movimentacoes
int desempenhoGetMovimentacoes(Desempenho *d);

// devolve o tempo da ordenacao, em segundos
double desempenhoGetSegundos(Desempenho *d);

// soma quantidade ao numero de comparacoes
void desempenhoContaComparacoes(Desempenho *d, int quantidade);

// soma quantidade ao numero de movimentacoes
void desempenhoContaMovimentacoes(Desempenho *d, int quantidade);

// imprime no terminal o nome do algoritmo, as comparacoes, as movimentacoes e o tempo com 5 casas decimais
void desempenhoImprimir(Desempenho *d, char *algoritmo);

#endif
