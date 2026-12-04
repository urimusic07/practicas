/*
 * Archivo: main.c
 * Proyecto final: interfaz del catálogo de especies de Pokémon.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "conjunto.h"
#include "pokemones.h"
#include "persistencia.h"

#define RUTA_DATOS "pokemones.csv"

static int leerTexto(const char *mensaje, char *texto, size_t capacidad) {
    printf("%s", mensaje);
    if (fgets(texto, (int)capacidad, stdin) == NULL)
        return 0;

    size_t salto = strcspn(texto, "\n");
    if (*(texto + salto) == '\n') {
        *(texto + salto) = '\0';
    } else {
        int caracter;
        while ((caracter = getchar()) != '\n' && caracter != EOF)
            ;
    }

    size_t longitud = strlen(texto);
    if (longitud > 0 && *(texto + longitud - 1) == '\r')
        *(texto + longitud - 1) = '\0';

    for (const char *p = texto; *p != '\0'; p++) {
        if (!isspace((unsigned char)*p))
            return 1;
    }
    return 0;
}

static int leerEntero(const char *mensaje, int *valor) {
    char linea[64];
    if (!leerTexto(mensaje, linea, sizeof linea))
        return 0;

    const char *inicio = linea;
    while (isspace((unsigned char)*inicio))
        inicio++;

    errno = 0;
    char *fin = NULL;
    long numero = strtol(inicio, &fin, 10);
    if (errno == ERANGE || fin == inicio || numero < INT_MIN || numero > INT_MAX)
        return 0;

    while (isspace((unsigned char)*fin))
        fin++;
    if (*fin != '\0')
        return 0;

    *valor = (int)numero;
    return 1;
}

static int capturarPokemon(Pokemon *pokemon) {
    memset(pokemon, 0, sizeof *pokemon);
    if (!leerEntero("ID (Pokédex Nacional): ", &pokemon->id) || pokemon->id <= 0 ||
        !leerTexto("Nombre: ", pokemon->nombre, sizeof pokemon->nombre) ||
        strchr(pokemon->nombre, ',') != NULL ||
        !leerTexto("Tipo principal: ", pokemon->tipo, sizeof pokemon->tipo) ||
        strchr(pokemon->tipo, ',') != NULL ||
        !leerEntero("Ataque base: ", &pokemon->ataque_base) || pokemon->ataque_base <= 0) {
        printf("Datos inválidos (verifique valores positivos y sin comas).\n");
        return 0;
    }
    return 1;
}

static void agregarPokemon(Conjunto *pokemones) {
    Pokemon pokemon;
    if (!capturarPokemon(&pokemon))
        return;

    if (buscarElementoOrdenado(pokemones, &pokemon) != -1) {
        printf("No fue posible agregar: el ID ya existe.\n");
        return;
    }

    if (agregarElemento(pokemones, &pokemon)) {
        ordenarConjunto(pokemones);
        printf("Pokémon agregado.\n");
    } else {
        printf("No fue posible agregar: error al reservar memoria.\n");
    }
}

static void buscarPokemon(Conjunto *pokemones) {
    Pokemon criterio = {0};
    if (!leerEntero("ID a buscar: ", &criterio.id) || criterio.id <= 0) {
        printf("ID inválido.\n");
        return;
    }

    int indice = buscarElementoOrdenado(pokemones, &criterio);
    if (indice == -1) {
        printf("Pokémon no encontrado.\n");
        return;
    }
    printf("\nID | Nombre | Tipo | Ataque Base\n");
    printf("----------------------------------\n");
    mostrarPokemon((const Pokemon *)obtenerElemento(pokemones, indice));
}

static void buscarPorTipo(Conjunto *pokemones) {
    char tipo[LONGITUD_TIPO];
    if (!leerTexto("Tipo a buscar: ", tipo, sizeof tipo)) {
        printf("Tipo inválido.\n");
        return;
    }

    int encontrados = 0;
    for (int indice = 0; indice < pokemones->cantidad; indice++) {
        const Pokemon *actual = (const Pokemon *)obtenerElemento(pokemones, indice);
        if (coincideTipoPokemon(actual, tipo)) {
            if (encontrados == 0) {
                printf("\nID | Nombre | Tipo | Ataque Base\n");
                printf("----------------------------------\n");
            }
            mostrarPokemon(actual);
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("No se encontraron Pokémon del tipo '%s'.\n", tipo);
}

static void actualizarAtaquePokemon(Conjunto *pokemones) {
    Pokemon criterio = {0};
    if (!leerEntero("ID del Pokémon a actualizar: ", &criterio.id) || criterio.id <= 0) {
        printf("ID inválido.\n");
        return;
    }

    int indice = buscarElementoOrdenado(pokemones, &criterio);
    if (indice == -1) {
        printf("Pokémon no encontrado.\n");
        return;
    }

    int nuevoAtaque;
    if (!leerEntero("Nuevo ataque base: ", &nuevoAtaque) ||
        !actualizarAtaqueBase((Pokemon *)obtenerElemento(pokemones, indice), nuevoAtaque)) {
        printf("Ataque inválido (debe ser un entero positivo).\n");
        return;
    }

    printf("Ataque base actualizado.\n");
}

static void eliminarPokemon(Conjunto *pokemones) {
    Pokemon criterio = {0};
    if (!leerEntero("ID a eliminar: ", &criterio.id) || criterio.id <= 0) {
        printf("ID inválido.\n");
        return;
    }
    if (eliminarElemento(pokemones, &criterio))
        printf("Pokémon eliminado.\n");
    else
        printf("Pokémon no encontrado.\n");
}

static void reemplazarPokemon(Conjunto *pokemones) {
    Pokemon criterio = {0};
    if (!leerEntero("ID del Pokémon a reemplazar: ", &criterio.id) || criterio.id <= 0) {
        printf("ID inválido.\n");
        return;
    }

    if (buscarElementoOrdenado(pokemones, &criterio) == -1) {
        printf("Pokémon no encontrado.\n");
        return;
    }

    printf("Ingrese los nuevos datos de la especie:\n");
    Pokemon nuevo;
    if (!capturarPokemon(&nuevo))
        return;

    if (reemplazarElemento(pokemones, &criterio, &nuevo)) {
        ordenarConjunto(pokemones);
        printf("Pokémon reemplazado.\n");
    } else {
        printf("No fue posible reemplazar: el nuevo ID ya existe en el catálogo.\n");
    }
}

static void mostrarPokemones(Conjunto *pokemones) {
    if (pokemones->cantidad == 0) {
        printf("No hay Pokémon registrados.\n");
        return;
    }
    printf("\nID | Nombre | Tipo | Ataque Base\n");
    printf("----------------------------------\n");
    for (int indice = 0; indice < pokemones->cantidad; indice++)
        mostrarPokemon((const Pokemon *)obtenerElemento(pokemones, indice));
}

static void mostrarRankingPorAtaque(const Conjunto *pokemones) {
    if (pokemones->cantidad == 0) {
        printf("No hay Pokémon registrados.\n");
        return;
    }

    Conjunto copia;
    if (!inicializarConjunto(&copia, pokemones->cantidad, sizeof(Pokemon),
                             compararPokemonesPorAtaque)) {
        printf("Error al reservar memoria para ordenar por ataque.\n");
        return;
    }

    if (copiarConjunto(pokemones, &copia) == -1) {
        vaciarConjunto(&copia);
        printf("Error al copiar el catálogo.\n");
        return;
    }

    ordenarConjunto(&copia);
    printf("\nRanking por Ataque Base (mayor a menor)\n");
    printf("ID | Nombre | Tipo | Ataque Base\n");
    printf("----------------------------------\n");
    for (int indice = 0; indice < copia.cantidad; indice++)
        mostrarPokemon((const Pokemon *)obtenerElemento(&copia, indice));

    vaciarConjunto(&copia);
}

static void mostrarMenu(void) {
    printf("\nCatálogo de Especies de Pokémon\n");
    printf("1. Agregar Pokémon\n");
    printf("2. Buscar Pokémon por ID (Búsqueda binaria)\n");
    printf("3. Buscar Pokémon por tipo\n");
    printf("4. Actualizar ataque base\n");
    printf("5. Eliminar Pokémon\n");
    printf("6. Reemplazar Pokémon\n");
    printf("7. Mostrar catálogo\n");
    printf("8. Ordenar catálogo por ID\n");
    printf("9. Mostrar ranking por ataque base\n");
    printf("10. Guardar y salir\n");
}

int main(void) {
    Conjunto pokemones;
    if (!inicializarConjunto(&pokemones, 1, sizeof(Pokemon),
                             compararPokemones)) {
        fprintf(stderr, "No fue posible iniciar el catálogo.\n");
        return EXIT_FAILURE;
    }

    int cargados = cargarPokemones(RUTA_DATOS, &pokemones);
    if (cargados == -1) {
        printf("No fue posible cargar %s; el catálogo inicia vacío.\n",
               RUTA_DATOS);
    } else {
        ordenarConjunto(&pokemones);
        printf("Pokémon cargados: %d\n", cargados);
    }

    int salir = 0;
    while (!salir) {
        int opcion;
        mostrarMenu();
        if (!leerEntero("Opción: ", &opcion)) {
            if (feof(stdin))
                salir = 1;
            else
                printf("Opción inválida.\n");
            continue;
        }

        switch (opcion) {
            case 1:
                agregarPokemon(&pokemones);
                break;
            case 2:
                buscarPokemon(&pokemones);
                break;
            case 3:
                buscarPorTipo(&pokemones);
                break;
            case 4:
                actualizarAtaquePokemon(&pokemones);
                break;
            case 5:
                eliminarPokemon(&pokemones);
                break;
            case 6:
                reemplazarPokemon(&pokemones);
                break;
            case 7:
                mostrarPokemones(&pokemones);
                break;
            case 8:
                ordenarConjunto(&pokemones);
                printf("Catálogo ordenado por ID.\n");
                break;
            case 9:
                mostrarRankingPorAtaque(&pokemones);
                break;
            case 10:
                salir = 1;
                break;
            default:
                printf("Opción inválida.\n");
        }
    }

    int guardados = guardarPokemones(RUTA_DATOS, &pokemones);
    vaciarConjunto(&pokemones);
    if (guardados == -1) {
        fprintf(stderr, "No fue posible guardar el catálogo.\n");
        return EXIT_FAILURE;
    }
    printf("Pokémon guardados: %d\n", guardados);
    return EXIT_SUCCESS;
}