# tp3 - aeds i (ccf211) - ordenacao de pokemon (selectionsort e quicksort)
#
# compilar:
#   linux:   make
#   windows: mingw32-make
#
# executar (o arquivo de entrada vai na linha de comando; sem ele, o programa pede o caminho):
#   linux e git bash: ./tp3 testes/teste_100.txt
#   windows (cmd):    tp3.exe testes\teste_100.txt
#   pelo make:        make run                             (usa o ARQ abaixo)
#                     make run ARQ=testes/teste_1000.txt   (no windows: mingw32-make run ARQ=testes/teste_1000.txt)
#                     make testes                          (roda n = 100, 1000 e 10000, um depois do outro)
#
# saida: saida.txt, na pasta de onde o programa foi chamado (cada execucao grava por cima da anterior)
#
# limpar:
#   linux:   make clean
#   windows: mingw32-make clean

# compilador e flags
CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -Iinclude

# no windows o gcc grava tp3.exe: com o .exe no alvo, o make reconhece o executavel e nao religa a cada chamada
ifeq ($(OS),Windows_NT)
EXE = .exe
else
EXE =
endif

# diretorios e arquivos
SRC_DIR = src
BIN     = tp3$(EXE)
ARQ     = testes/teste_100.txt

SRCS = main.c \
       $(SRC_DIR)/pokemon.c \
       $(SRC_DIR)/pokelista.c \
       $(SRC_DIR)/desempenho.c \
       $(SRC_DIR)/pokecenter.c \
       $(SRC_DIR)/analise.c

# troca a extensao .c por .o
OBJS = $(SRCS:.c=.o)

HDRS = include/pokemon.h include/pokelista.h include/desempenho.h \
       include/pokecenter.h include/analise.h

.PHONY: all run testes clean

# regra padrao
all: $(BIN)

# linkagem final
$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $(BIN) $(OBJS)

# compilacao de cada .c; qualquer .h alterado recompila tudo
%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

# executar com o arquivo de ARQ
run: $(BIN)
	./$(BIN) $(ARQ)

# executar os tres tamanhos pedidos no enunciado
testes: $(BIN)
	./$(BIN) testes/teste_100.txt
	./$(BIN) testes/teste_1000.txt
	./$(BIN) testes/teste_10000.txt

# limpar arquivos compilados: no windows o mingw32-make usa o sh se ele estiver no PATH (git bash) e o cmd se nao estiver,
# entao tenta os dois comandos; o - ignora o erro do que nao existir naquele terminal
clean:
	-rm -f $(BIN) $(OBJS)
ifeq ($(OS),Windows_NT)
	-del /Q /F $(BIN) $(subst /,\,$(OBJS))
endif
