/*
 * Archivo: persistencia.c
 * Implementación de las funciones de lectura y escritura según persistencia.h.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pokemones.h"
#include "persistencia.h"

#define LONGITUD_LINEA 192
#define CABECERA_CSV "id,nombre,tipo,ataque_base"

static int leerLineaArchivo(FILE *archivo, char *buffer, size_t capacidad) {
    if (fgets(buffer, (int)capacidad, archivo) == NULL)
        return 0;

    size_t longitud = strcspn(buffer, "\r\n");
    if (*(buffer + longitud) == '\0' && !feof(archivo))
        return -1;

    if (*(buffer + longitud) == '\r') {
        char siguiente = *(buffer + longitud + 1);
        if (siguiente != '\n' && siguiente != '\0')
            return -1;
    }

    *(buffer + longitud) = '\0';
    return 1;
}

static int parsearEnteroPositivo(const char *texto, int *destino) {
    if (texto == NULL || *texto == '\0')
        return 0;

    for (const char *p = texto; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p))
            return 0;
    }

    errno = 0;
    char *fin = NULL;
    long valor = strtol(texto, &fin, 10);
    if (errno == ERANGE || fin == texto || *fin != '\0' ||
        valor <= 0 || valor > INT_MAX)
        return 0;

    *destino = (int)valor;
    return 1;
}

static int contieneCaracterVisible(const char *texto) {
    if (texto == NULL)
        return 0;
    for (const char *p = texto; *p != '\0'; p++) {
        if (!isspace((unsigned char)*p))
            return 1;
    }
    return 0;
}

static int parsearPokemonCSV(const char *linea, Pokemon *pokemon) {
    char copia[LONGITUD_LINEA];
    if (strlen(linea) >= sizeof copia)
        return 0;
    strcpy(copia, linea);

    char *colId = copia;
    char *coma1 = strchr(colId, ',');
    if (coma1 == NULL)
        return 0;
    *coma1 = '\0';

    char *colNombre = coma1 + 1;
    char *coma2 = strchr(colNombre, ',');
    if (coma2 == NULL)
        return 0;
    *coma2 = '\0';

    char *colTipo = coma2 + 1;
    char *coma3 = strchr(colTipo, ',');
    if (coma3 == NULL)
        return 0;
    *coma3 = '\0';

    char *colAtaque = coma3 + 1;
    if (strchr(colAtaque, ',') != NULL)
        return 0;

    if (*colId == '\0' || !contieneCaracterVisible(colNombre) ||
        !contieneCaracterVisible(colTipo) || *colAtaque == '\0')
        return 0;

    if (strlen(colNombre) >= LONGITUD_NOMBRE ||
        strlen(colTipo) >= LONGITUD_TIPO)
        return 0;

    if (!parsearEnteroPositivo(colId, &pokemon->id))
        return 0;

    if (!parsearEnteroPositivo(colAtaque, &pokemon->ataque_base))
        return 0;

    memset(pokemon->nombre, 0, sizeof pokemon->nombre);
    memset(pokemon->tipo, 0, sizeof pokemon->tipo);
    strcpy(pokemon->nombre, colNombre);
    strcpy(pokemon->tipo, colTipo);

    return 1;
}

int cargarPokemones(const char *ruta, Conjunto *pokemones) {
    if (ruta == NULL || pokemones == NULL ||
        pokemones->tamElemento != sizeof(Pokemon) ||
        pokemones->comparar == NULL ||
        pokemones->cantidad < 0)
        return -1;

    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL)
        return -1;

    char linea[LONGITUD_LINEA];
    int estadoCabecera = leerLineaArchivo(archivo, linea, sizeof linea);
    if (estadoCabecera != 1 || strcmp(linea, CABECERA_CSV) != 0) {
        fclose(archivo);
        return -1;
    }

    Conjunto temporal;
    if (!inicializarConjunto(&temporal, 1, pokemones->tamElemento,
                             pokemones->comparar)) {
        fclose(archivo);
        return -1;
    }

    int estadoLinea;
    while ((estadoLinea = leerLineaArchivo(archivo, linea, sizeof linea)) != 0) {
        if (estadoLinea == -1) {
            vaciarConjunto(&temporal);
            fclose(archivo);
            return -1;
        }

        Pokemon pokemon;
        if (!parsearPokemonCSV(linea, &pokemon)) {
            vaciarConjunto(&temporal);
            fclose(archivo);
            return -1;
        }

        if (buscarElemento(pokemones, &pokemon) != -1 ||
            !agregarElemento(&temporal, &pokemon)) {
            vaciarConjunto(&temporal);
            fclose(archivo);
            return -1;
        }
    }

    if (ferror(archivo)) {
        vaciarConjunto(&temporal);
        fclose(archivo);
        return -1;
    }

    if (fclose(archivo) != 0) {
        vaciarConjunto(&temporal);
        return -1;
    }

    /* Pre-reservar capacidad para que la carga en pokemones sea atómica. */
    if (temporal.cantidad > 0) {
        if (pokemones->cantidad > INT_MAX - temporal.cantidad) {
            vaciarConjunto(&temporal);
            return -1;
        }
        int nuevaCantidad = pokemones->cantidad + temporal.cantidad;
        if (pokemones->capacidad < nuevaCantidad) {
            if ((size_t)nuevaCantidad > SIZE_MAX / pokemones->tamElemento) {
                vaciarConjunto(&temporal);
                return -1;
            }
            void *memoria = realloc(pokemones->elementos,
                                    (size_t)nuevaCantidad * pokemones->tamElemento);
            if (memoria == NULL) {
                vaciarConjunto(&temporal);
                return -1;
            }
            pokemones->elementos = memoria;
            pokemones->capacidad = nuevaCantidad;
        }
    }

    int agregados = 0;
    for (int i = 0; i < temporal.cantidad; i++) {
        void *elem = obtenerElemento(&temporal, i);
        if (!agregarElemento(pokemones, elem)) {
            vaciarConjunto(&temporal);
            return -1;
        }
        agregados++;
    }

    vaciarConjunto(&temporal);
    return agregados;
}

int guardarPokemones(const char *ruta, const Conjunto *pokemones) {
    if (ruta == NULL || pokemones == NULL ||
        pokemones->tamElemento != sizeof(Pokemon) ||
        pokemones->cantidad < 0 ||
        (pokemones->cantidad > 0 && pokemones->elementos == NULL))
        return -1;

    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL)
        return -1;

    if (fprintf(archivo, "%s\n", CABECERA_CSV) < 0) {
        fclose(archivo);
        return -1;
    }

    const unsigned char *inicio = pokemones->elementos;
    int guardados = 0;
    for (int indice = 0; indice < pokemones->cantidad; indice++) {
        const Pokemon *actual =
            (const Pokemon *)(inicio +
                              (size_t)indice * pokemones->tamElemento);

        if (fprintf(archivo, "%d,%s,%s,%d\n",
                    actual->id,
                    actual->nombre,
                    actual->tipo,
                    actual->ataque_base) < 0) {
            fclose(archivo);
            return -1;
        }
        guardados++;
    }

    if (ferror(archivo)) {
        fclose(archivo);
        return -1;
    }

    if (fclose(archivo) != 0)
        return -1;

    return guardados;
}