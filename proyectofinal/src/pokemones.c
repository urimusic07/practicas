/*
 * Archivo: pokemones.c
 * Implementación de las operaciones propias de una especie de Pokémon.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <ctype.h>
#include <stdio.h>

#include "pokemones.h"

int compararPokemones(const void *pokemonA, const void *pokemonB) {
    if (pokemonA == NULL || pokemonB == NULL)
        return 0;

    const Pokemon *a = (const Pokemon *)pokemonA;
    const Pokemon *b = (const Pokemon *)pokemonB;

    if (a->id > b->id) {
        return 1;
    } else if (a->id < b->id) {
        return -1;
    } else {
        return 0;
    }
}

int compararPokemonesPorAtaque(const void *pokemonA, const void *pokemonB) {
    if (pokemonA == NULL || pokemonB == NULL)
        return 0;

    const Pokemon *a = (const Pokemon *)pokemonA;
    const Pokemon *b = (const Pokemon *)pokemonB;

    if (a->ataque_base > b->ataque_base)
        return -1;
    if (a->ataque_base < b->ataque_base)
        return 1;
    return compararPokemones(pokemonA, pokemonB);
}

int actualizarAtaqueBase(Pokemon *pokemon, int nuevoAtaque) {
    if (pokemon == NULL || nuevoAtaque <= 0)
        return 0;

    pokemon->ataque_base = nuevoAtaque;
    return 1;
}

int coincideTipoPokemon(const Pokemon *pokemon, const char *tipo) {
    if (pokemon == NULL || tipo == NULL)
        return 0;

    const char *p1 = pokemon->tipo;
    const char *p2 = tipo;
    while (*p1 != '\0' && *p2 != '\0') {
        if (tolower((unsigned char)*p1) != tolower((unsigned char)*p2))
            return 0;
        p1++;
        p2++;
    }
    return *p1 == '\0' && *p2 == '\0';
}

void mostrarPokemon(const Pokemon *pokemon) {
    if (pokemon == NULL)
        return;

    printf("%d | %s | %s | %d\n",
           pokemon->id,
           pokemon->nombre,
           pokemon->tipo,
           pokemon->ataque_base);
}