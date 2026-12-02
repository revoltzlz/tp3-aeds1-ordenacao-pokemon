#include <stdio.h>
#include <string.h>

#include "analise.h"

// le a quantidade de pokemon e devolve 0 se o arquivo nao comecar por um inteiro maior ou igual a 0
int leQuantidade(FILE *entrada, int *n)
{
    if (fscanf(entrada, "%d", n) != 1 || *n < 0) {
        printf("Erro: arquivo incompleto ou mal formado (quantidade de Pokemon).\n");
        return 0;
    }

    return 1;
}

// le as n linhas de pokemon e registra cada um nos dois centros; devolve 0 se o arquivo acabar antes ou tiver algo fora do formato
int leRecuperados(FILE *entrada, int n, PokeCenter *centroSelection, PokeCenter *centroQuick)
{
    // valores iniciais: se o fscanf falhar, nada fica com lixo de memoria
    char nome[TAM_NOME] = "";
    char tipo[TAM_TIPO] = "";
    int i, numPokedex = 0, poder = 0;
    Pokemon p;

    for (i = 0; i < n; i++) {
        // as larguras 29 e 19 (o tamanho do vetor menos o '\0') impedem que um nome ou tipo comprido estoure o vetor
        if (fscanf(entrada, "%d %29s %19s %d", &numPokedex, nome, tipo, &poder) != 4) {
            printf("Erro: arquivo incompleto ou mal formado (Pokemon %d de %d).\n", i + 1, n);
            return 0;
        }

        pokemonInicializar(&p, numPokedex, nome, tipo, poder);

        // cada algoritmo ordena a sua propria copia: assim os dois partem exatamente da mesma lista, na ordem do arquivo
        if (!pokecenterRegistrarRecuperado(centroSelection, &p) || !pokecenterRegistrarRecuperado(centroQuick, &p)) {
            printf("Erro: a lista de recuperados ficou cheia (Pokemon %d de %d).\n", i + 1, n);
            return 0;
        }
    }

    return 1;
}

// devolve 1 se os dois centros guardam os mesmos pokemon, na mesma ordem
int listasIguais(PokeCenter *a, PokeCenter *b)
{
    int i;
    Pokemon *pa;
    Pokemon *pb;

    if (pokecenterGetQtdRecuperados(a) != pokecenterGetQtdRecuperados(b)) {
        return 0;
    }

    for (i = 0; i < pokecenterGetQtdRecuperados(a); i++) {
        pa = pokecenterGetRecuperado(a, i);
        pb = pokecenterGetRecuperado(b, i);

        if (pokemonGetNumPokedex(pa) != pokemonGetNumPokedex(pb) || pokemonGetPoder(pa) != pokemonGetPoder(pb) ||
            strcmp(pokemonGetNome(pa), pokemonGetNome(pb)) != 0 || strcmp(pokemonGetTipo(pa), pokemonGetTipo(pb)) != 0) {
            return 0;
        }
    }

    return 1;
}

// devolve o texto "sim" para 1 e "nao" para 0
char *simNao(int valor)
{
    if (valor) {
        return "sim";
    }

    return "nao";
}

// imprime se cada lista ficou em ordem e se as duas ficaram iguais
void imprimeConferencia(PokeCenter *centroSelection, PokeCenter *centroQuick)
{
    printf("=== Conferencia dos Resultados ===\n");
    printf("Lista do SelectionSort em ordem: %s\n", simNao(pokecenterEstaOrdenado(centroSelection)));
    printf("Lista do QuickSort em ordem: %s\n", simNao(pokecenterEstaOrdenado(centroQuick)));
    printf("As duas listas ordenadas sao iguais: %s\n\n", simNao(listasIguais(centroSelection, centroQuick)));
}

int analiseOrdenacao(char *caminho)
{
    FILE *entrada;
    int n = 0, criouSelection, criouQuick, deuCerto;
    PokeCenter centroSelection, centroQuick;
    Desempenho desempenhoSelection, desempenhoQuick;

    printf("Lendo arquivo: %s\n\n", caminho);

    entrada = fopen(caminho, "r");
    if (entrada == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo %s.\n", caminho);
        return 0;
    }

    if (!leQuantidade(entrada, &n)) {
        fclose(entrada);
        return 0;
    }

    // os dois centros sao sempre inicializados: assim os pokecenterLiberar do fim valem em qualquer caminho, ate quando a lista nao foi criada
    criouSelection = pokecenterInicializar(&centroSelection, n);
    criouQuick = pokecenterInicializar(&centroQuick, n);

    if (!criouSelection || !criouQuick) {
        printf("Erro: memoria insuficiente.\n");
        deuCerto = 0;
    } 
    
    else {
        deuCerto = leRecuperados(entrada, n, &centroSelection, &centroQuick);
    }

    fclose(entrada);

    if (deuCerto) {
        printf("=== Ordenacao dos Pokemon Recuperados ===\n");
        printf("Quantidade de Pokemon (n): %d\n", n);
        printf("Criterio: poder crescente; no empate, numero na Pokedex crescente\n\n");

        pokecenterSelectionSort(&centroSelection, &desempenhoSelection);
        pokecenterQuickSort(&centroQuick, &desempenhoQuick);

        desempenhoImprimir(&desempenhoSelection, "SelectionSort");
        printf("\n");
        desempenhoImprimir(&desempenhoQuick, "QuickSort");
        printf("\n");

        imprimeConferencia(&centroSelection, &centroQuick);

        // a conferencia acima mostra que as duas listas ficaram iguais, entao basta gravar uma delas
        if (!pokecenterGerarRelatorio(&centroQuick, ARQUIVO_SAIDA)) {
            printf("Erro: nao foi possivel gravar o arquivo de saida.\n");
            deuCerto = 0;
        }

        else {
            printf("=== Arquivo de Saida ===\n");
            printf("Lista ordenada gravada em: %s\n", ARQUIVO_SAIDA);
        }
    }

    // libera tudo em qualquer caminho: pokecenterLiberar de lista nao criada nao faz nada
    pokecenterLiberar(&centroSelection);
    pokecenterLiberar(&centroQuick);

    return deuCerto;
}
