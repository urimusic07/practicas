/*
 * Archivo: persistencia.c
 * Completen las funciones de lectura y escritura según persistencia.h.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "estudiante.h"
#include "persistencia.h"

#define LONGITUD_LINEA 192
#define CABECERA_CSV "matricula,nombres,apellidos,promedio"

static int leerLineaArchivo(FILE *archivo, char *buffer, size_t capacidad) {
    if (fgets(buffer, (int)capacidad, archivo) == NULL)
        return 0;

    size_t longitud = strcspn(buffer, "\r\n");
    if (*(buffer + longitud) == '\0' && !feof(archivo))
        return -1;

    *(buffer + longitud) = '\0';
    return 1;
}

static int parsearEstudianteCSV(const char *linea, Estudiante *estudiante) {
    char copia[LONGITUD_LINEA];
    if (strlen(linea) >= sizeof copia)
        return 0;
    strcpy(copia, linea);

    char *colMatricula = copia;
    char *coma1 = strchr(colMatricula, ',');
    if (coma1 == NULL)
        return 0;
    *coma1 = '\0';

    char *colNombres = coma1 + 1;
    char *coma2 = strchr(colNombres, ',');
    if (coma2 == NULL)
        return 0;
    *coma2 = '\0';

    char *colApellidos = coma2 + 1;
    char *coma3 = strchr(colApellidos, ',');
    if (coma3 == NULL)
        return 0;
    *coma3 = '\0';

    char *colPromedio = coma3 + 1;
    if (strchr(colPromedio, ',') != NULL)
        return 0;

    if (*colMatricula == '\0' || *colNombres == '\0' ||
        *colApellidos == '\0' || *colPromedio == '\0')
        return 0;

    if (strlen(colNombres) >= LONGITUD_NOMBRE ||
        strlen(colApellidos) >= LONGITUD_NOMBRE)
        return 0;

    char extra;
    if (sscanf(colMatricula, "%d%c", &estudiante->matricula, &extra) != 1)
        return 0;

    if (sscanf(colPromedio, "%f%c", &estudiante->promedio, &extra) != 1)
        return 0;

    memset(&estudiante->nombre, 0, sizeof estudiante->nombre);
    strcpy(estudiante->nombre.nombres, colNombres);
    strcpy(estudiante->nombre.apellidos, colApellidos);

    return 1;
}

int cargarEstudiantes(const char *ruta, Conjunto *estudiantes) {
    if (ruta == NULL || estudiantes == NULL)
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
    if (!inicializarConjunto(&temporal, 1, estudiantes->tamElemento,
                             estudiantes->comparar)) {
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

        Estudiante estudiante;
        if (!parsearEstudianteCSV(linea, &estudiante)) {
            vaciarConjunto(&temporal);
            fclose(archivo);
            return -1;
        }

        if (buscarElemento(estudiantes, &estudiante) != -1 ||
            !agregarElemento(&temporal, &estudiante)) {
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

    int agregados = 0;
    for (int i = 0; i < temporal.cantidad; i++) {
        void *elem = obtenerElemento(&temporal, i);
        if (!agregarElemento(estudiantes, elem)) {
            vaciarConjunto(&temporal);
            return -1;
        }
        agregados++;
    }

    vaciarConjunto(&temporal);
    return agregados;
}

int guardarEstudiantes(const char *ruta, const Conjunto *estudiantes) {
    if (ruta == NULL || estudiantes == NULL)
        return -1;

    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL)
        return -1;

    if (fprintf(archivo, "%s\n", CABECERA_CSV) < 0) {
        fclose(archivo);
        return -1;
    }

    const unsigned char *inicio = estudiantes->elementos;
    int guardados = 0;
    for (int indice = 0; indice < estudiantes->cantidad; indice++) {
        const Estudiante *actual =
            (const Estudiante *)(inicio +
                                 (size_t)indice * estudiantes->tamElemento);

        if (fprintf(archivo, "%d,%s,%s,%.2f\n",
                    actual->matricula,
                    actual->nombre.nombres,
                    actual->nombre.apellidos,
                    actual->promedio) < 0) {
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