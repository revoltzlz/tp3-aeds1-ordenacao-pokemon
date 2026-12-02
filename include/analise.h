#ifndef ANALISE_H
#define ANALISE_H

// analise: sistema de controle do tp3 (le os recuperados, ordena com os dois algoritmos, mede, confere e grava a saida)

#include "pokecenter.h"

// tamanho do vetor do caminho digitado: 260 e o maior caminho aceito pelo windows
#define TAM_CAMINHO 260

// nome do arquivo de saida: cada execucao grava por cima do arquivo da execucao anterior
#define ARQUIVO_SAIDA "saida.txt"

// le a quantidade de pokemon e devolve 0 se o arquivo nao comecar por um inteiro maior ou igual a 0
int leQuantidade(FILE *entrada, int *n);

// le as n linhas de pokemon e registra cada um nos dois centros; devolve 0 se o arquivo acabar antes ou tiver algo fora do formato
int leRecuperados(FILE *entrada, int n, PokeCenter *centroSelection, PokeCenter *centroQuick);

// devolve 1 se os dois centros guardam os mesmos pokemon, na mesma ordem
int listasIguais(PokeCenter *a, PokeCenter *b);

// devolve o texto "sim" para 1 e "nao" para 0
char *simNao(int valor);

// imprime se cada lista ficou em ordem e se as duas ficaram iguais
void imprimeConferencia(PokeCenter *centroSelection, PokeCenter *centroQuick);

// le o arquivo, ordena os recuperados com o selectionsort e com o quicksort, imprime as metricas e grava a saida; devolve 0 se algo falhar
int analiseOrdenacao(char *caminho);

#endif
