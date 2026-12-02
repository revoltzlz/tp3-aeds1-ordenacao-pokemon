#include <stdio.h>
#include <time.h>

#include "pokecenter.h"

// devolve 1 se a deve vir antes de b: menor poder e, no empate de poder, menor numero na pokedex
int chaveMenor(Pokemon *a, Pokemon *b)
{
    if (pokemonGetPoder(a) != pokemonGetPoder(b)) {
        return pokemonGetPoder(a) < pokemonGetPoder(b);
    }

    return pokemonGetNumPokedex(a) < pokemonGetNumPokedex(b);
}

// o mesmo teste da chaveMenor, contado como uma comparacao: toda comparacao das ordenacoes passa por aqui, entao nenhuma fica sem contar
int vemAntes(Pokemon *a, Pokemon *b, Desempenho *d)
{
    desempenhoContaComparacoes(d, 1);

    return chaveMenor(a, b);
}

// troca os pokemon das posicoes a e b usando uma variavel auxiliar: cada troca conta 1 movimentacao
void trocaPokemon(Pokelista *lista, int a, int b, Desempenho *d)
{
    Pokemon aux;

    aux = *pokelistaGetPokemon(lista, a);
    pokelistaSetPokemon(lista, a, pokelistaGetPokemon(lista, b));
    pokelistaSetPokemon(lista, b, &aux);

    desempenhoContaMovimentacoes(d, 1);
}

// selectionsort (ziviani, projeto de algoritmos, cap. 4): a cada passo i, acha o menor do resto da lista e o troca com o da posicao i
void selection(Pokelista *lista, Desempenho *d)
{
    int i, j, menor;
    int n = pokelistaGetTamanho(lista);

    for (i = 0; i < n - 1; i++) {
        menor = i;
        for (j = i + 1; j < n; j++) {
            if (vemAntes(pokelistaGetPokemon(lista, j), pokelistaGetPokemon(lista, menor), d)) {
                menor = j;
            }
        }

        // troca mesmo quando menor == i, como no ziviani: por isso as movimentacoes sao sempre n - 1
        trocaPokemon(lista, i, menor, d);
    }
}

// particao do quicksort (ziviani, projeto de algoritmos, cap. 4): deixa da esquerda ate j os que nao passam do pivo e de i ate a direita os que nao ficam abaixo dele
void particao(Pokelista *lista, int esq, int dir, int *i, int *j, Desempenho *d)
{
    Pokemon pivo;

    *i = esq;
    *j = dir;

    // o pivo e o pokemon do meio: assim uma lista ja ordenada ou invertida nao cai no pior caso; copiar o pivo nao conta, so as trocas contam como movimentacao
    pivo = *pokelistaGetPokemon(lista, (*i + *j) / 2);

    do {
        // o proprio pivo para os dois while na primeira volta, entao i e j nunca saem da faixa esq..dir
        while (vemAntes(pokelistaGetPokemon(lista, *i), &pivo, d)) {
            (*i)++;
        }
        while (vemAntes(&pivo, pokelistaGetPokemon(lista, *j), d)) {
            (*j)--;
        }

        if (*i <= *j) {
            trocaPokemon(lista, *i, *j, d);
            (*i)++;
            (*j)--;
        }
    } while (*i <= *j);
}

// ordena a faixa esq..dir: particiona e ordena, por recursao, as duas partes que sobraram
void ordena(Pokelista *lista, int esq, int dir, Desempenho *d)
{
    int i, j;

    particao(lista, esq, dir, &i, &j, d);

    if (esq < j) {
        ordena(lista, esq, j, d);
    }
    if (i < dir) {
        ordena(lista, i, dir, d);
    }
}

int pokecenterInicializar(PokeCenter *cp, int capacidade)
{
    return pokelistaInicializar(&cp->recuperados, capacidade);
}

int pokecenterRegistrarRecuperado(PokeCenter *cp, Pokemon *p)
{
    return pokelistaInserir(&cp->recuperados, p);
}

int pokecenterGetQtdRecuperados(PokeCenter *cp)
{
    return pokelistaGetTamanho(&cp->recuperados);
}

Pokemon *pokecenterGetRecuperado(PokeCenter *cp, int i)
{
    return pokelistaGetPokemon(&cp->recuperados, i);
}

void pokecenterSelectionSort(PokeCenter *cp, Desempenho *d)
{
    clock_t inicio, fim;

    desempenhoInicializar(d);

    // o clock fica so em volta da ordenacao: leitura, impressao e gravacao nao entram no tempo medido
    inicio = clock();
    selection(&cp->recuperados, d);
    fim = clock();

    desempenhoSetSegundos(d, (double) (fim - inicio) / CLOCKS_PER_SEC);
}

void pokecenterQuickSort(PokeCenter *cp, Desempenho *d)
{
    clock_t inicio, fim;
    int n = pokelistaGetTamanho(&cp->recuperados);

    desempenhoInicializar(d);

    inicio = clock();

    // lista com 0 ou 1 pokemon ja esta ordenada; com 0, a particao leria a posicao do meio de uma lista vazia
    if (n > 1) {
        ordena(&cp->recuperados, 0, n - 1, d);
    }

    fim = clock();

    desempenhoSetSegundos(d, (double) (fim - inicio) / CLOCKS_PER_SEC);
}

int pokecenterEstaOrdenado(PokeCenter *cp)
{
    int i;
    int n = pokelistaGetTamanho(&cp->recuperados);

    // a conferencia nao entra nas metricas, por isso usa a chaveMenor, que nao conta
    for (i = 1; i < n; i++) {
        if (chaveMenor(pokelistaGetPokemon(&cp->recuperados, i), pokelistaGetPokemon(&cp->recuperados, i - 1))) {
            return 0;
        }
    }

    return 1;
}

int pokecenterGerarRelatorio(PokeCenter *cp, char *nomeArquivo)
{
    FILE *saida;

    saida = fopen(nomeArquivo, "w");
    if (saida == NULL) {
        return 0;
    }

    fprintf(saida, "Pokemon recuperados em ordem crescente de poder (no empate, de numero na Pokedex)\n");
    fprintf(saida, "Quantidade: %d\n\n", pokecenterGetQtdRecuperados(cp));

    pokelistaImprimir(&cp->recuperados, saida);

    fclose(saida);

    return 1;
}

void pokecenterLiberar(PokeCenter *cp)
{
    pokelistaLiberar(&cp->recuperados);
}
