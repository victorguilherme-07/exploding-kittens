# Makefile
# Compila o jogo com o comando: make

# compilador usado
CC = gcc

# opcoes: mostra todos os avisos e usa o padrao C99
CFLAGS = -Wall -Wextra -std=c99

# regra principal: gera o programa "kittens" a partir dos arquivos .c
kittens: main.c src/logica.c src/interface.c src/logica.h src/interface.h
	$(CC) $(CFLAGS) -o kittens main.c src/logica.c src/interface.c

# regra para apagar o programa gerado: make clean
clean:
	rm -f kittens kittens.exe
