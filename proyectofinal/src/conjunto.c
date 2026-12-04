/*
 * Archivo: conjunto.c
 * Implementación de un conjunto genérico con almacenamiento dinámico.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "conjunto.h"

/* Inicializa el conjunto y reserva un arreglo lleno de bytes con valor 0. */
int inicializarConjunto(Conjunto *conjunto, int capacidadInicial,
                        size_t tamElemento, Comparador comparar) {
    if (conjunto == NULL || comparar == NULL || capacidadInicial <= 0 || tamElemento == 0) {
        return 0;
    }
    if ((size_t)capacidadInicial > SIZE_MAX / tamElemento) {
        return 0;
    }

    void *memoria = calloc((size_t)capacidadInicial, tamElemento);
    if (memoria == NULL) {
        return 0;
    }

    conjunto->elementos = memoria;
    conjunto->cantidad = 0;
    conjunto->capacidad = capacidadInicial;
    conjunto->tamElemento = tamElemento;
    conjunto->comparar = comparar;
    return 1;
}

void *obtenerElemento(Conjunto *conjunto, int indice) {
    if (conjunto == NULL || conjunto->elementos == NULL)
        return NULL;
    if (indice < 0 || indice >= conjunto->cantidad)
        return NULL;
    unsigned char *inicio = conjunto->elementos;
    return inicio + (size_t)indice * conjunto->tamElemento;
}

/* Busca con el comparador sólo en las posiciones utilizadas. */
int buscarElemento(const Conjunto *conjunto, const void *elemento) {
    if (conjunto == NULL || elemento == NULL ||
        conjunto->elementos == NULL || conjunto->comparar == NULL)
        return -1;
    const unsigned char *inicio = conjunto->elementos;
    for (int indice = 0; indice < conjunto->cantidad; indice++) {
        const void *actual = inicio + (size_t)indice * conjunto->tamElemento;
        if (conjunto->comparar(actual, elemento) == 0)
            return indice;
    }
    return -1;
}

/* Agrega un elemento y duplica la capacidad cuando el arreglo está lleno. */
int agregarElemento(Conjunto *conjunto, const void *elemento) {
    if (conjunto == NULL || elemento == NULL ||
        conjunto->tamElemento == 0 || conjunto->comparar == NULL)
        return 0;
    if (buscarElemento(conjunto, elemento) != -1)
        return 0;

    if (conjunto->cantidad >= conjunto->capacidad) {
        int nuevaCap;
        if (conjunto->capacidad <= 0) {
            nuevaCap = 1;
        } else {
            if (conjunto->capacidad > INT_MAX / 2)
                return 0;
            nuevaCap = conjunto->capacidad * 2;
        }

        if ((size_t)nuevaCap > SIZE_MAX / conjunto->tamElemento)
            return 0;

        void *temp = realloc(conjunto->elementos, (size_t)nuevaCap * conjunto->tamElemento);
        if (temp == NULL)
            return 0;
        conjunto->elementos = temp;
        conjunto->capacidad = nuevaCap;
    }

    unsigned char *inicio = (unsigned char *)conjunto->elementos;
    unsigned char *destino = inicio + (size_t)conjunto->cantidad * conjunto->tamElemento;
    memcpy(destino, elemento, conjunto->tamElemento);
    conjunto->cantidad++;
    return 1;
}

/* Elimina un elemento y conserva el orden de los restantes. */
int eliminarElemento(Conjunto *conjunto, const void *elemento) {
    if (conjunto == NULL || elemento == NULL)
        return 0;
    int indice = buscarElemento(conjunto, elemento);
    if (indice == -1)
        return 0;

    unsigned char *inicio = (unsigned char *)conjunto->elementos;
    for (int i = indice; i < conjunto->cantidad - 1; i++) {
        unsigned char *actual = inicio + (size_t)i * conjunto->tamElemento;
        unsigned char *siguiente = inicio + (size_t)(i + 1) * conjunto->tamElemento;
        memcpy(actual, siguiente, conjunto->tamElemento);
    }

    conjunto->cantidad--;
    return 1;
}

/* Sustituye un elemento sin introducir elementos repetidos. */
int reemplazarElemento(Conjunto *conjunto, const void *elemento,
                       const void *reemplazo) {
    if (conjunto == NULL || elemento == NULL || reemplazo == NULL)
        return 0;
    int posExistente = buscarElemento(conjunto, elemento);
    if (posExistente == -1)
        return 0;

    int posReemplazo = buscarElemento(conjunto, reemplazo);
    if (posReemplazo != -1)
        return 0;

    unsigned char *destino = (unsigned char *)obtenerElemento(conjunto, posExistente);
    memcpy(destino, reemplazo, conjunto->tamElemento);
    return 1;
}

/* Libera el arreglo y deja el conjunto listo para volver a crecer. */
void vaciarConjunto(Conjunto *conjunto) {
    if (conjunto == NULL) {
        return;
    }

    if (conjunto->elementos != NULL) {
        free(conjunto->elementos);
        conjunto->elementos = NULL;
    }

    conjunto->cantidad = 0;
    conjunto->capacidad = 0;
}

/* Copia todos los elementos y amplía el destino cuando hace falta. */
int copiarConjunto(const Conjunto *origen, Conjunto *destino) {
    if (origen == NULL || destino == NULL || origen == destino)
        return -1;
    if (origen->tamElemento == 0 || origen->tamElemento != destino->tamElemento)
        return -1;
    if (origen->cantidad < 0 || (origen->cantidad > 0 && origen->elementos == NULL))
        return -1;

    if (origen->cantidad > 0 && destino->capacidad < origen->cantidad) {
        if ((size_t)origen->cantidad > SIZE_MAX / destino->tamElemento)
            return -1;
        void *temporal = realloc(destino->elementos,
                                 (size_t)origen->cantidad * destino->tamElemento);
        if (temporal == NULL)
            return -1;
        destino->elementos = temporal;
        destino->capacidad = origen->cantidad;
    }

    if (origen->cantidad > 0) {
        memcpy(destino->elementos, origen->elementos,
               (size_t)origen->cantidad * origen->tamElemento);
    }

    destino->cantidad = origen->cantidad;
    return destino->cantidad;
}

/* Comprueba si todos los elementos de A pertenecen a B. */
int esSubconjunto(const Conjunto *conjuntoA, const Conjunto *conjuntoB) {
    if (conjuntoA == NULL || conjuntoB == NULL) {
        return 0;
    }
    if (conjuntoA->cantidad == 0) {
        return 1;
    }
    for (int i = 0; i < conjuntoA->cantidad; i++) {
        const void *elemento = obtenerElemento((Conjunto *)conjuntoA, i);
        if (buscarElemento(conjuntoB, elemento) == -1) {
            return 0;
        }
    }
    return 1;
}

/* Comprueba si ambos conjuntos contienen los mismos elementos. */
int sonConjuntosIguales(const Conjunto *conjuntoA, const Conjunto *conjuntoB) {
    if (conjuntoA == NULL || conjuntoB == NULL) {
        return 0;
    }
    if (conjuntoA->cantidad != conjuntoB->cantidad) {
        return 0;
    }
    for (int i = 0; i < conjuntoA->cantidad; i++) {
        const void *elemento = obtenerElemento((Conjunto *)conjuntoA, i);
        if (buscarElemento(conjuntoB, elemento) == -1) {
            return 0;
        }
    }
    return 1;
}

/* Calcula la unión y reserva de antemano la capacidad necesaria. */
int unirConjuntos(const Conjunto *conjuntoA, const Conjunto *conjuntoB, Conjunto *resultado) {
    if (conjuntoA == NULL || conjuntoB == NULL || resultado == NULL)
        return -1;
    if (resultado == conjuntoA || resultado == conjuntoB)
        return -1;
    if (resultado->tamElemento == 0 ||
        conjuntoA->tamElemento != resultado->tamElemento ||
        conjuntoB->tamElemento != resultado->tamElemento)
        return -1;
    if (conjuntoA->cantidad < 0 || conjuntoB->cantidad < 0)
        return -1;
    if (conjuntoA->cantidad > INT_MAX - conjuntoB->cantidad)
        return -1;

    int capNecesaria = conjuntoA->cantidad + conjuntoB->cantidad;
    if (capNecesaria > 0 && resultado->capacidad < capNecesaria) {
        if ((size_t)capNecesaria > SIZE_MAX / resultado->tamElemento)
            return -1;
        void *temporal = realloc(resultado->elementos,
                                 (size_t)capNecesaria * resultado->tamElemento);
        if (temporal == NULL)
            return -1;
        resultado->elementos = temporal;
        resultado->capacidad = capNecesaria;
    }

    if (copiarConjunto(conjuntoA, resultado) == -1)
        return -1;

    for (int i = 0; i < conjuntoB->cantidad; i++) {
        const void *elemB = obtenerElemento((Conjunto *)conjuntoB, i);
        if (buscarElemento(conjuntoA, elemB) == -1) {
            unsigned char *inicio = (unsigned char *)resultado->elementos;
            void *destino = inicio + (size_t)resultado->cantidad * resultado->tamElemento;
            memcpy(destino, elemB, resultado->tamElemento);
            resultado->cantidad++;
        }
    }
    return resultado->cantidad;
}

/* Calcula la intersección y reserva de antemano la capacidad necesaria. */
int intersectarConjuntos(const Conjunto *conjuntoA, const Conjunto *conjuntoB, Conjunto *resultado) {
    if (conjuntoA == NULL || conjuntoB == NULL || resultado == NULL)
        return -1;
    if (resultado == conjuntoA || resultado == conjuntoB)
        return -1;
    if (resultado->tamElemento == 0 ||
        conjuntoA->tamElemento != resultado->tamElemento ||
        conjuntoB->tamElemento != resultado->tamElemento)
        return -1;
    if (conjuntoA->cantidad < 0 || conjuntoB->cantidad < 0)
        return -1;

    if (conjuntoA->cantidad > 0 && resultado->capacidad < conjuntoA->cantidad) {
        if ((size_t)conjuntoA->cantidad > SIZE_MAX / resultado->tamElemento)
            return -1;
        void *temporal = realloc(resultado->elementos,
                                 (size_t)conjuntoA->cantidad * resultado->tamElemento);
        if (temporal == NULL)
            return -1;
        resultado->elementos = temporal;
        resultado->capacidad = conjuntoA->cantidad;
    }

    resultado->cantidad = 0;

    for (int i = 0; i < conjuntoA->cantidad; i++) {
        const void *elemA = obtenerElemento((Conjunto *)conjuntoA, i);
        if (buscarElemento(conjuntoB, elemA) != -1) {
            unsigned char *inicio = (unsigned char *)resultado->elementos;
            void *destino = inicio + (size_t)resultado->cantidad * resultado->tamElemento;
            memcpy(destino, elemA, resultado->tamElemento);
            resultado->cantidad++;
        }
    }
    return resultado->cantidad;
}

/* Calcula la diferencia y reserva de antemano la capacidad necesaria. */
int diferenciarConjuntos(const Conjunto *conjuntoA, const Conjunto *conjuntoB, Conjunto *resultado) {
    if (conjuntoA == NULL || conjuntoB == NULL || resultado == NULL)
        return -1;
    if (resultado == conjuntoA || resultado == conjuntoB)
        return -1;
    if (resultado->tamElemento == 0 ||
        conjuntoA->tamElemento != resultado->tamElemento ||
        conjuntoB->tamElemento != resultado->tamElemento)
        return -1;
    if (conjuntoA->cantidad < 0 || conjuntoB->cantidad < 0)
        return -1;

    if (conjuntoA->cantidad > 0 && resultado->capacidad < conjuntoA->cantidad) {
        if ((size_t)conjuntoA->cantidad > SIZE_MAX / resultado->tamElemento)
            return -1;
        void *temporal = realloc(resultado->elementos,
                                 (size_t)conjuntoA->cantidad * resultado->tamElemento);
        if (temporal == NULL)
            return -1;
        resultado->elementos = temporal;
        resultado->capacidad = conjuntoA->cantidad;
    }
    resultado->cantidad = 0;

    for (int i = 0; i < conjuntoA->cantidad; i++) {
        const void *elemA = obtenerElemento((Conjunto *)conjuntoA, i);
        if (buscarElemento(conjuntoB, elemA) == -1) {
            unsigned char *inicio = (unsigned char *)resultado->elementos;
            void *destino = inicio + (size_t)resultado->cantidad * resultado->tamElemento;
            memcpy(destino, elemA, resultado->tamElemento);
            resultado->cantidad++;
        }
    }
    return resultado->cantidad;
}

/* Intercambia registros completos mediante almacenamiento temporal dinámico. */
int intercambiarElementos(Conjunto *conjunto, int indiceA, int indiceB) {
    if (conjunto == NULL || conjunto->elementos == NULL)
        return 0;
    if (indiceA < 0 || indiceA >= conjunto->cantidad ||
        indiceB < 0 || indiceB >= conjunto->cantidad)
        return 0;
    if (indiceA == indiceB)
        return 1;

    void *temporal = malloc(conjunto->tamElemento);
    if (temporal == NULL)
        return 0;

    unsigned char *inicio = (unsigned char *)conjunto->elementos;
    void *elementoA = inicio + (size_t)indiceA * conjunto->tamElemento;
    void *elementoB = inicio + (size_t)indiceB * conjunto->tamElemento;

    memcpy(temporal, elementoA, conjunto->tamElemento);
    memcpy(elementoA, elementoB, conjunto->tamElemento);
    memcpy(elementoB, temporal, conjunto->tamElemento);

    free(temporal);
    return 1;
}

/* Ordena con el mismo comparador que determina la pertenencia. */
void ordenarConjunto(Conjunto *conjunto) {
    if (conjunto == NULL || conjunto->elementos == NULL ||
        conjunto->comparar == NULL || conjunto->cantidad <= 1) {
        return;
    }

    for (int i = 0; i < conjunto->cantidad - 1; i++) {
        for (int j = 0; j < conjunto->cantidad - i - 1; j++) {
            void *elem1 = obtenerElemento(conjunto, j);
            void *elem2 = obtenerElemento(conjunto, j + 1);

            if (conjunto->comparar(elem1, elem2) > 0) {
                intercambiarElementos(conjunto, j, j + 1);
            }
        }
    }
}

/* Busca mediante búsqueda binaria en un conjunto ya ordenado. */
int buscarElementoOrdenado(const Conjunto *conjunto, const void *elemento) {
    if (conjunto == NULL || elemento == NULL || conjunto->comparar == NULL) {
        return -1;
    }
    if (conjunto->cantidad == 0 || conjunto->elementos == NULL) {
        return -1;
    }

    int izquierda = 0;
    int derecha = conjunto->cantidad - 1;

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;
        void *elemMedio = obtenerElemento((Conjunto *)conjunto, medio);
        int comparacion = conjunto->comparar(elemMedio, elemento);

        if (comparacion == 0) {
            return medio;
        } else if (comparacion < 0) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }

    return -1;
}

/* Muestra el contenido mediante la función correspondiente al tipo. */
void mostrarConjunto(const Conjunto *conjunto, MostrarElemento mostrar) {
    if (conjunto == NULL || mostrar == NULL)
        return;
    if (conjunto->cantidad > 0 && conjunto->elementos == NULL)
        return;

    const unsigned char *inicio = conjunto->elementos;
    printf("{");
    for (int indice = 0; indice < conjunto->cantidad; indice++) {
        if (indice > 0)
            printf(", ");
        mostrar(inicio + (size_t)indice * conjunto->tamElemento);
    }
    printf("}\n");
}