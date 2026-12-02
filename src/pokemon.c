#include <stdio.h>
#include <string.h>

#include "pokemon.h"

void pokemonInicializar(Pokemon *p, int numPokedex, char *nome, char *tipo, int poder)
{
    pokemonSetNumPokedex(p, numPokedex);
    pokemonSetNome(p, nome);
    pokemonSetTipo(p, tipo);
    pokemonSetPoder(p, poder);
}

void pokemonSetNumPokedex(Pokemon *p, int numPokedex)
{
    p->numPokedex = numPokedex;
}

void pokemonSetNome(Pokemon *p, char *nome)
{
    // o '\0' explicito e necessario: o strncpy nao termina a string quando o texto de origem enche o limite
    strncpy(p->nome, nome, TAM_NOME - 1);
    p->nome[TAM_NOME - 1] = '\0';
}

void pokemonSetTipo(Pokemon *p, char *tipo)
{
    strncpy(p->tipo, tipo, TAM_TIPO - 1);
    p->tipo[TAM_TIPO - 1] = '\0';
}

void pokemonSetPoder(Pokemon *p, int poder)
{
    p->poder = poder;
}

int pokemonGetNumPokedex(Pokemon *p)
{
    return p->numPokedex;
}

char *pokemonGetNome(Pokemon *p)
{
    return p->nome;
}

char *pokemonGetTipo(Pokemon *p)
{
    return p->tipo;
}

int pokemonGetPoder(Pokemon *p)
{
    return p->poder;
}

void pokemonImprimir(Pokemon *p, FILE *saida)
{
    // o %03d mantem o zero a esquerda, como em 025; as larguras alinham as colunas no arquivo de saida
    fprintf(saida, "Pokedex: %03d | Nome: %-12s | Tipo: %-10s | Poder: %3d\n",
        pokemonGetNumPokedex(p), pokemonGetNome(p), pokemonGetTipo(p), pokemonGetPoder(p));
}
