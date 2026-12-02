#ifndef POKECENTER_H
#define POKECENTER_H

// centro de pesquisa: guarda os pokemon recuperados e os ordena pelo poder (no empate, pelo numero na pokedex)

#include "pokelista.h"
#include "desempenho.h"

typedef struct {
    Pokelista recuperados;
} PokeCenter;

int chaveMenor(Pokemon *a, Pokemon *b);

// o mesmo teste da chaveMenor, contado como uma comparacao: toda comparacao das ordenacoes passa por aqui, entao nenhuma fica sem contar
int vemAntes(Pokemon *a, Pokemon *b, Desempenho *d);

// troca os pokemon das posicoes a e b usando uma variavel auxiliar: cada troca conta 1 movimentacao
void trocaPokemon(Pokelista *lista, int a, int b, Desempenho *d);

// selectionsort (ziviani, projeto de algoritmos, cap. 4): a cada passo i, acha o menor do resto da lista e o troca com o da posicao i
void selection(Pokelista *lista, Desempenho *d);

// particao do quicksort (ziviani, projeto de algoritmos, cap. 4): deixa da esquerda ate j os que nao passam do pivo e de i ate a direita os que nao ficam abaixo dele
void particao(Pokelista *lista, int esq, int dir, int *i, int *j, Desempenho *d);

// ordena a faixa esq..dir: particiona e ordena, por recursao, as duas partes que sobraram
void ordena(Pokelista *lista, int esq, int dir, Desempenho *d);

// cria a lista de recuperados vazia, com lugar para capacidade pokemon, e devolve 0 se faltar memoria
int pokecenterInicializar(PokeCenter *cp, int capacidade);

// insere uma copia do pokemon no fim da lista de recuperados e devolve 0 se a lista ja esta cheia
int pokecenterRegistrarRecuperado(PokeCenter *cp, Pokemon *p);

// devolve quantos pokemon foram recuperados
int pokecenterGetQtdRecuperados(PokeCenter *cp);

// devolve o endereco, somente para leitura, do recuperado da posicao i (i de 0 a quantidade - 1)
Pokemon *pokecenterGetRecuperado(PokeCenter *cp, int i);

// ordena os recuperados com o selectionsort e guarda em d as comparacoes, as movimentacoes e o tempo
void pokecenterSelectionSort(PokeCenter *cp, Desempenho *d);

// ordena os recuperados com o quicksort e guarda em d as comparacoes, as movimentacoes e o tempo
void pokecenterQuickSort(PokeCenter *cp, Desempenho *d);

// devolve 1 se os recuperados estao em ordem crescente de poder e, no empate, de numero na pokedex
int pokecenterEstaOrdenado(PokeCenter *cp);

// grava no arquivo a listagem dos recuperados, na ordem atual, e devolve 0 se nao conseguir abrir o arquivo para escrita
int pokecenterGerarRelatorio(PokeCenter *cp, char *nomeArquivo);

// libera a lista de recuperados
void pokecenterLiberar(PokeCenter *cp);

#endif
