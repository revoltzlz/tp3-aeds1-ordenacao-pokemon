# TP3 — Ordenação de Pokémon (AEDS I)

Trabalho Prático 3 de **Algoritmos e Estruturas de Dados I (CCF 211)**, UFV *campus* Florestal, 2026.

**Dupla:** Gabriel Henrique R. Macedo e Diego Soares Carvalho.

O programa lê N Pokémon de um arquivo (número na Pokédex, nome, tipo e poder), guarda-os numa lista vetorial dentro de um Centro de Pesquisa e os ordena por **poder crescente** (no empate, **número na Pokédex crescente**) com dois algoritmos:

- **SelectionSort**, o algoritmo simples;
- **QuickSort**, o algoritmo sofisticado.

Os dois seguem a forma do Ziviani (*Projeto de Algoritmos*, cap. 4), com índices de 0 a n − 1. Para cada um, o programa conta as comparações, as movimentações e o tempo gasto só na ordenação, mostra essas métricas no terminal e grava a lista ordenada em `saida.txt`.

## Como compilar

É preciso ter o `gcc` e o `make`.

```sh
make             # Linux
mingw32-make     # Windows (MinGW / MSYS2)
```

## Como executar

O arquivo de entrada vai na linha de comando. Sem ele, o programa pede o caminho pelo teclado.

```sh
./tp3 testes/teste_100.txt          # Linux e Git Bash
tp3.exe testes\teste_100.txt        # Windows (cmd)

make run                            # roda com testes/teste_100.txt
make run ARQ=testes/teste_1000.txt  # roda com outro arquivo
make testes                         # roda n = 100, 1000 e 10000, um depois do outro
make clean                          # apaga o executável e os .o
```

No Windows, use `mingw32-make` no lugar de `make`.

## Formato da entrada

A primeira linha tem a quantidade N de Pokémon. Cada uma das N linhas seguintes tem o número na Pokédex, o nome, o tipo e o poder, separados por espaço:

```
10
1 Bulbasaur Planta 40
4 Charmander Fogo 50
7 Squirtle Agua 30
...
```

Se o arquivo não existir, terminar antes das N linhas ou tiver algo fora desse formato, o programa avisa e termina com código 1.

## Saída

No terminal, para cada algoritmo, o número de comparações, o número de movimentações e o tempo (em segundos, com 5 casas decimais). Em seguida, a conferência: se cada lista ficou em ordem e se as duas listas ordenadas são iguais.

```
--- SelectionSort ---
Comparacoes:    4950
Movimentacoes:  99
Tempo:          0.00100 segundos

--- QuickSort ---
Comparacoes:    940
Movimentacoes:  175
Tempo:          0.00000 segundos

=== Conferencia dos Resultados ===
Lista do SelectionSort em ordem: sim
Lista do QuickSort em ordem: sim
As duas listas ordenadas sao iguais: sim
```

A lista ordenada é gravada em `saida.txt`, na pasta de onde o programa foi chamado. Cada execução grava por cima da anterior.

## Como as métricas são contadas

- **Comparação:** cada comparação entre dois Pokémon pelo critério poder/Pokédex (cada chamada de `vemAntes`), mesmo quando ela precisa olhar os dois campos. Toda comparação dos dois algoritmos passa por essa função.
- **Movimentação:** cada troca de dois Pokémon na lista (`trocaPokemon`) conta 1. Copiar o pivô do QuickSort para uma variável não conta.
- **Tempo:** medido com `clock()` só em volta do algoritmo; leitura, impressão e gravação ficam de fora. No Windows o `clock()` tem resolução de 1 ms, então tempos menores que isso aparecem como `0.00000`.

Cada algoritmo ordena a sua própria cópia da lista, as duas na ordem do arquivo, então os dois partem da mesma entrada.

## Resultados

Comparações e movimentações com os arquivos oficiais (esses números não dependem da máquina):

| n      | SelectionSort: comparações | SelectionSort: movimentações | QuickSort: comparações | QuickSort: movimentações |
|-------:|---------------------------:|-----------------------------:|-----------------------:|-------------------------:|
| 100    | 4.950                      | 99                           | 940                    | 175                      |
| 1.000  | 499.500                    | 999                          | 13.704                 | 2.547                    |
| 10.000 | 49.995.000                 | 9.999                        | 174.416                | 34.187                   |

O SelectionSort faz sempre n(n − 1)/2 comparações e n − 1 trocas, qualquer que seja a ordem da entrada (ele troca mesmo quando o menor já está na posição certa, como no Ziviani). O QuickSort usa o pivô do meio da faixa, o que evita o pior caso em listas já ordenadas ou invertidas.

Os tempos medidos e os gráficos estão em [`apresentacao/slides.pdf`](apresentacao/slides.pdf).

Os contadores são `int`: cabem até n ≈ 65.600. Acima disso, o número de comparações do SelectionSort passa do maior `int` e aparece negativo.

## Organização do código

```
Makefile               compilar, executar (run, testes) e limpar, no Windows e no Linux
main.c                 recebe o arquivo (argv[1] ou teclado) e chama a análise
include/, src/
  pokemon              TAD Pokémon: número na Pokédex, nome, tipo e poder
  pokelista            TAD PokeLista: lista vetorial de Pokémon, alocada do tamanho lido
  desempenho           TAD Desempenho: comparações, movimentações e tempo de uma execução
  pokecenter           Centro de Pesquisa: guarda os recuperados e tem as duas ordenações
  analise              controle: lê o arquivo, ordena, mede, confere e grava a saída
testes/                arquivos de entrada
apresentacao/          slides.pdf, a apresentação do trabalho
```

## Testes

| Arquivo | O que testa |
|---|---|
| `teste_100.txt`, `teste_1000.txt`, `teste_10000.txt`, `teste_50000.txt` | os tamanhos pedidos no enunciado (e um maior) |
| `exemplo_enunciado.txt` | o exemplo de 10 Pokémon usado nos slides |
| `ordenado_1000.txt`, `invertido_1000.txt`, `iguais_1000.txt` | entrada já ordenada, invertida e com todos os registros iguais |
| `piorcaso_select.txt`, `piorcaso_quick.txt` | n = 10, com as contagens esperadas anotadas no fim do arquivo |
| `teste_0.txt`, `teste_1.txt`, `teste_2.txt` | listas com 0, 1 e 2 Pokémon |
| `teste_-1.txt` | quantidade negativa (o programa deve recusar) |
