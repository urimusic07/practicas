/*
 * Archivo: persistencia.h
 * Operaciones para conservar el catálogo de especies de Pokémon en un CSV.
 */

#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "conjunto.h"

/*
 * El CSV comienza con la cabecera:
 * id,nombre,tipo,ataque_base
 *
 * Cada línea posterior contiene una especie de Pokémon. El nombre y el tipo
 * pueden tener espacios, pero no comas.
 */

/*
 * Carga los registros en un conjunto inicializado. Regresa la cantidad
 * agregada o -1 si no puede abrir, leer, validar o cerrar el archivo.
 */
int cargarPokemones(const char *ruta, Conjunto *pokemones);

/*
 * Sobrescribe el CSV con los registros del conjunto. Regresa la cantidad
 * guardada o -1 si no puede abrir, escribir o cerrar el archivo.
 */
int guardarPokemones(const char *ruta, const Conjunto *pokemones);

#endif