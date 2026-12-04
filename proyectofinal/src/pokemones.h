/*
 * Archivo: pokemones.h
 * Modelo y operaciones propias de una especie de Pokémon.
 */

#ifndef POKEMONES_H
#define POKEMONES_H

#define LONGITUD_NOMBRE 40
#define LONGITUD_TIPO 25

typedef struct Pokemon {
    int id;
    char nombre[LONGITUD_NOMBRE];
    char tipo[LONGITUD_TIPO];
    int ataque_base;
} Pokemon;

/* Compara especies por número de Pokédex (ID) para determinar pertenencia y orden. */
int compararPokemones(const void *pokemonA, const void *pokemonB);

/* Compara especies de mayor a menor ataque base (desempata por ID ascendente). */
int compararPokemonesPorAtaque(const void *pokemonA, const void *pokemonB);

/* Modifica el ataque base si el valor es positivo; regresa 1 si actualiza o 0 si falla. */
int actualizarAtaqueBase(Pokemon *pokemon, int nuevoAtaque);

/* Comprueba si el tipo del Pokémon coincide (sin distinguir mayúsculas/minúsculas). */
int coincideTipoPokemon(const Pokemon *pokemon, const char *tipo);

/* Muestra los campos de la especie en una línea. */
void mostrarPokemon(const Pokemon *pokemon);

#endif