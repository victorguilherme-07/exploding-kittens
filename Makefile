CC = gcc
CFLAGS = -Wall -Wextra -std=c99

kittens: main.c src/logica.c src/interface.c src/logica.h src/interface.h
	$(CC) $(CFLAGS) -o kittens main.c src/logica.c src/interface.c

clean:
	rm -f kittens kittens.exe
