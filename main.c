// programa principal do tp3 de aeds i: recebe o arquivo de entrada na linha de comando, ou pelo teclado, e chama a analise

#include <stdio.h>
#include "analise.h"

int main(int argc, char *argv[])
{
    // valor inicial: se o scanf falhar, o vetor nao fica com lixo
    char digitado[TAM_CAMINHO] = "";
    char *caminho;

    // argv[0] e o nome do programa, entao o arquivo de entrada e o argv[1]; sem ele, o caminho vem do teclado
    if (argc >= 2) {
        caminho = argv[1];
    } 
    
    else {
        printf("Digite o caminho do arquivo de entrada: ");

        if (scanf("%s", digitado) != 1) {
            printf("\nErro: nenhum caminho foi digitado.\n");
            return 1;
        }

        caminho = digitado;
    }

    if (!analiseOrdenacao(caminho)) {
        return 1;
    }

    return 0;
}
