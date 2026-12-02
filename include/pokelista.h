#ifndef POKELISTA_H
#define POKELISTA_H

#include <stdio.h>

#include "pokemon.h"

// pokelista: lista vetorial de pokemon (os itens ficam lado a lado num vetor, nas posicoes 0 a tamanho - 1)

typedef struct {
    Pokemon *itens;
    int tamanho;
    int capacidade;
} Pokelista;

// cria a lista vazia com lugar para capacidade pokemon e devolve 0 se faltar memoria
int pokelistaInicializar(Pokelista *pl, int capacidade);

// insere uma copia do pokemon no fim e devolve 0 se a lista ja esta cheia
int pokelistaInserir(Pokelista *pl, const Pokemon *p);

// devolve o endereco, somente para leitura, do pokemon da posicao i (i de 0 a tamanho - 1)
Pokemon *pokelistaGetPokemon(const Pokelista *pl, int i);

// copia o pokemon para a posicao i, por cima do que estava la (i de 0 a tamanho - 1)
void pokelistaSetPokemon(Pokelista *pl, int i, const Pokemon *p);

// devolve quantos pokemon a lista guarda
int pokelistaGetTamanho(const Pokelista *pl);

// devolve 1 se a lista nao tem nenhum pokemon
int pokelistaVazia(const Pokelista *pl);

// escreve todos os pokemon, um por linha, na saida (stdout para o terminal ou um arquivo ja aberto)
void pokelistaImprimir(const Pokelista *pl, FILE *saida);

// libera o vetor da lista
void pokelistaLiberar(Pokelista *pl);

#endif
