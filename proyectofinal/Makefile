CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wpedantic -std=c11

MODULOS = conjunto.c pokemones.c persistencia.c
OBJETOS = $(MODULOS:.c=.o)

.PHONY: all test clean

all: pokedex

pokedex: $(OBJETOS) main.o
	$(CC) $(CFLAGS) -o pokedex $(OBJETOS) main.o

test: $(OBJETOS) test_catalogo.o
	$(CC) $(CFLAGS) -o run_tests $(OBJETOS) test_catalogo.o
	./run_tests

conjunto.o: conjunto.c conjunto.h
pokemones.o: pokemones.c pokemones.h
persistencia.o: persistencia.c persistencia.h pokemones.h conjunto.h
main.o: main.c conjunto.h pokemones.h persistencia.h
test_catalogo.o: test_catalogo.c conjunto.h pokemones.h persistencia.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f pokedex run_tests *.o test_pokemon_tmp.csv test_pokemon_malo_tmp.csv