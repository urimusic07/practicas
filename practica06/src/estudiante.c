/*
 * Archivo: estudiante.c
 * Completen la comparación; se conservan las otras operaciones de la práctica 4.
 * Autoría: Molina Fuentes Uri israel.
 */

#include <stdio.h>

#include "estudiante.h"

int compararEstudiantes(const void *estudianteA, const void *estudianteB) {
    if (estudianteA == NULL || estudianteB == NULL) return 0;

    const Estudiante *a = (const Estudiante *)estudianteA;
    const Estudiante *b = (const Estudiante *)estudianteB;

    if (a->matricula > b->matricula) {
        return 1;
    } else if (a->matricula < b->matricula) {
        return -1;
    } else {
        return 0;
    }
}


void actualizarPromedio(Estudiante *estudiante, float nuevoPromedio) {
    estudiante->promedio = nuevoPromedio;
}

void mostrarEstudiante(const Estudiante *estudiante) {
    printf("%d | %s %s | %.2f\n",
        estudiante->matricula,
        estudiante->nombre.nombres,
        estudiante->nombre.apellidos,
        estudiante->promedio);
}
