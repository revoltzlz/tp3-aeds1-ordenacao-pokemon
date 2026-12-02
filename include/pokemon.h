#ifndef POKEMON_H
#define POKEMON_H

#include <stdio.h>

// pokemon: os dados de um pokemon recuperado

// tamanho dos vetores
#define TAM_NOME 30
#define TAM_TIPO 20

typedef struct {
    int numPokedex;
    char nome[TAM_NOME];
    char tipo[TAM_TIPO];
    int poder;
} Pokemon;

// preenche os quatro campos, chamando os proprios set
void pokemonInicializar(Pokemon *p, int numPokedex, char *nome, char *tipo, int poder);

// atribui o numero na pokedex
void pokemonSetNumPokedex(Pokemon *p, int numPokedex);

// atribui o nome do pokemon
void pokemonSetNome(Pokemon *p, char *nome);

// atribui o tipo do pokemon
void pokemonSetTipo(Pokemon *p, char *tipo);

// atribui a pontuacao de poder
void pokemonSetPoder(Pokemon *p, int poder);

// devolve o numero na pokedex
int pokemonGetNumPokedex(Pokemon *p);

// devolve o endereco do nome
char *pokemonGetNome(Pokemon *p);

// devolve o endereco do tipo
char *pokemonGetTipo(Pokemon *p);

// devolve a pontuacao de poder
int pokemonGetPoder(Pokemon *p);

// escreve os quatro campos numa linha de saida (stdout para o terminal ou um arquivo ja aberto)
void pokemonImprimir(Pokemon *p, FILE *saida);

#endif
