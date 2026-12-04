/*
 * Archivo: test_catalogo.c
 * Pruebas unitarias de las operaciones principales y casos límite del catálogo.
 * Autoría: Molina Fuentes Uri Israel.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "conjunto.h"
#include "pokemones.h"
#include "persistencia.h"

static void probar_inicializacion_y_limites(void) {
    Conjunto c;

    /* Casos límite de inicialización inválida */
    assert(inicializarConjunto(NULL, 5, sizeof(Pokemon), compararPokemones) == 0);
    assert(inicializarConjunto(&c, 0, sizeof(Pokemon), compararPokemones) == 0);
    assert(inicializarConjunto(&c, -3, sizeof(Pokemon), compararPokemones) == 0);
    assert(inicializarConjunto(&c, 5, 0, compararPokemones) == 0);
    assert(inicializarConjunto(&c, 5, sizeof(Pokemon), NULL) == 0);

    /* Inicialización válida con capacidad 1 para forzar realloc pronto */
    assert(inicializarConjunto(&c, 1, sizeof(Pokemon), compararPokemones) == 1);
    assert(c.cantidad == 0);
    assert(c.capacidad == 1);

    /* Búsqueda y eliminación en conjunto vacío */
    Pokemon criterio = {25, "", "", 0};
    assert(buscarElemento(&c, &criterio) == -1);
    assert(buscarElementoOrdenado(&c, &criterio) == -1);
    assert(eliminarElemento(&c, &criterio) == 0);
    assert(obtenerElemento(&c, 0) == NULL);

    vaciarConjunto(&c);
    assert(c.elementos == NULL);
    assert(c.cantidad == 0);
    assert(c.capacidad == 0);

    /* Reutilización del conjunto tras vaciarlo */
    Pokemon p25 = {25, "Pikachu", "Electrico", 55};
    assert(agregarElemento(&c, &p25) == 1);
    assert(c.cantidad == 1);
    assert(c.capacidad == 1);
    vaciarConjunto(&c);
}

static void probar_agregar_duplicados_y_redimension(void) {
    Conjunto c;
    assert(inicializarConjunto(&c, 1, sizeof(Pokemon), compararPokemones) == 1);

    Pokemon p1 = {25, "Pikachu", "Electrico", 55};
    Pokemon p2 = {1, "Bulbasaur", "Planta", 49};
    Pokemon p3 = {4, "Charmander", "Fuego", 52};
    Pokemon duplicado = {25, "Pikachu Clon", "Electrico", 99};

    /* Agregar elementos y verificar expansión dinámica (capacidad 1 -> 2 -> 4) */
    assert(agregarElemento(&c, &p1) == 1);
    assert(c.cantidad == 1);
    assert(c.capacidad == 1);

    assert(agregarElemento(&c, &p2) == 1);
    assert(c.cantidad == 2);
    assert(c.capacidad == 2);

    assert(agregarElemento(&c, &p3) == 1);
    assert(c.cantidad == 3);
    assert(c.capacidad == 4);

    /* Caso límite: intentar agregar un ID repetido (propiedad de conjunto) */
    assert(agregarElemento(&c, &duplicado) == 0);
    assert(c.cantidad == 3);

    vaciarConjunto(&c);
}

static void probar_ordenamiento_y_busqueda_binaria(void) {
    Conjunto c;
    assert(inicializarConjunto(&c, 2, sizeof(Pokemon), compararPokemones) == 1);

    Pokemon p150 = {150, "Mewtwo", "Psiquico", 110};
    Pokemon p7 = {7, "Squirtle", "Agua", 48};
    Pokemon p25 = {25, "Pikachu", "Electrico", 55};
    Pokemon p1 = {1, "Bulbasaur", "Planta", 49};

    /* Insertar en desorden */
    assert(agregarElemento(&c, &p150) == 1);
    assert(agregarElemento(&c, &p7) == 1);
    assert(agregarElemento(&c, &p25) == 1);
    assert(agregarElemento(&c, &p1) == 1);

    /* Ordenar por burbuja según ID */
    ordenarConjunto(&c);

    assert(((Pokemon *)obtenerElemento(&c, 0))->id == 1);
    assert(((Pokemon *)obtenerElemento(&c, 1))->id == 7);
    assert(((Pokemon *)obtenerElemento(&c, 2))->id == 25);
    assert(((Pokemon *)obtenerElemento(&c, 3))->id == 150);

    /* Búsqueda binaria en extremos, centro e inexistente */
    Pokemon buscado = {0};
    buscado.id = 1;
    assert(buscarElementoOrdenado(&c, &buscado) == 0);

    buscado.id = 25;
    assert(buscarElementoOrdenado(&c, &buscado) == 2);

    buscado.id = 150;
    assert(buscarElementoOrdenado(&c, &buscado) == 3);

    buscado.id = 999;
    assert(buscarElementoOrdenado(&c, &buscado) == -1);

    /* Ordenamiento de dominio: ranking por ataque base descendente */
    Conjunto porAtaque;
    assert(inicializarConjunto(&porAtaque, 1, sizeof(Pokemon),
                               compararPokemonesPorAtaque) == 1);
    assert(copiarConjunto(&c, &porAtaque) == 4);
    ordenarConjunto(&porAtaque);

    assert(((Pokemon *)obtenerElemento(&porAtaque, 0))->id == 150);
    assert(((Pokemon *)obtenerElemento(&porAtaque, 1))->id == 25);
    assert(((Pokemon *)obtenerElemento(&porAtaque, 2))->id == 1);
    assert(((Pokemon *)obtenerElemento(&porAtaque, 3))->id == 7);

    vaciarConjunto(&porAtaque);
    vaciarConjunto(&c);
}

static void probar_dominio_pokemon(void) {
    Pokemon p = {6, "Charizard", "Fuego", 84};

    assert(actualizarAtaqueBase(&p, 100) == 1);
    assert(p.ataque_base == 100);

    /* Casos límite de ataque inválido */
    assert(actualizarAtaqueBase(&p, 0) == 0);
    assert(actualizarAtaqueBase(&p, -20) == 0);
    assert(actualizarAtaqueBase(NULL, 50) == 0);
    assert(p.ataque_base == 100);

    /* Coincidencia de tipo sin distinguir mayúsculas/minúsculas */
    assert(coincideTipoPokemon(&p, "fuego") == 1);
    assert(coincideTipoPokemon(&p, "FUEGO") == 1);
    assert(coincideTipoPokemon(&p, "Agua") == 0);
    assert(coincideTipoPokemon(NULL, "Fuego") == 0);
}

static void probar_reemplazar_y_eliminar(void) {
    Conjunto c;
    assert(inicializarConjunto(&c, 3, sizeof(Pokemon), compararPokemones) == 1);

    Pokemon p1 = {1, "Bulbasaur", "Planta", 49};
    Pokemon p4 = {4, "Charmander", "Fuego", 52};
    Pokemon p7 = {7, "Squirtle", "Agua", 48};

    agregarElemento(&c, &p1);
    agregarElemento(&c, &p4);
    agregarElemento(&c, &p7);

    /* Reemplazo válido por una evolución con nuevo ID no repetido */
    Pokemon p2 = {2, "Ivysaur", "Planta", 62};
    assert(reemplazarElemento(&c, &p1, &p2) == 1);
    assert(((Pokemon *)obtenerElemento(&c, 0))->id == 2);

    /* Caso límite: reemplazar por el mismo ID debe rechazarse */
    Pokemon mismoId = {2, "Ivysaur Shiny", "Planta", 70};
    assert(reemplazarElemento(&c, &p2, &mismoId) == 0);

    /* Caso límite: reemplazar por un ID que ya pertenece a otro elemento */
    Pokemon choque = {7, "Wartortle", "Agua", 63};
    assert(reemplazarElemento(&c, &p2, &choque) == 0);

    /* Caso límite: reemplazar un elemento que no existe */
    Pokemon inexistente = {99, "Kingler", "Agua", 130};
    assert(reemplazarElemento(&c, &inexistente, &choque) == 0);

    /* Eliminar elemento intermedio y verificar compactación del arreglo */
    assert(eliminarElemento(&c, &p4) == 1);
    assert(c.cantidad == 2);
    assert(((Pokemon *)obtenerElemento(&c, 0))->id == 2);
    assert(((Pokemon *)obtenerElemento(&c, 1))->id == 7);

    vaciarConjunto(&c);
}

static void probar_operaciones_conjuntos(void) {
    Conjunto a, b, res;
    assert(inicializarConjunto(&a, 2, sizeof(Pokemon), compararPokemones) == 1);
    assert(inicializarConjunto(&b, 2, sizeof(Pokemon), compararPokemones) == 1);
    assert(inicializarConjunto(&res, 1, sizeof(Pokemon), compararPokemones) == 1);

    Pokemon p1 = {1, "Bulbasaur", "Planta", 49};
    Pokemon p4 = {4, "Charmander", "Fuego", 52};
    Pokemon p7 = {7, "Squirtle", "Agua", 48};

    agregarElemento(&a, &p1);
    agregarElemento(&a, &p4);
    agregarElemento(&b, &p4);
    agregarElemento(&b, &p7);

    assert(unirConjuntos(&a, &b, &res) == 3);
    assert(intersectarConjuntos(&a, &b, &res) == 1);
    assert(((Pokemon *)obtenerElemento(&res, 0))->id == 4);
    assert(diferenciarConjuntos(&a, &b, &res) == 1);
    assert(((Pokemon *)obtenerElemento(&res, 0))->id == 1);

    vaciarConjunto(&a);
    vaciarConjunto(&b);
    vaciarConjunto(&res);
}

static void probar_persistencia_csv(void) {
    const char *archivo_prueba = "test_pokemon_tmp.csv";
    const char *archivo_invalido = "test_pokemon_malo_tmp.csv";

    Conjunto origen;
    assert(inicializarConjunto(&origen, 2, sizeof(Pokemon), compararPokemones) == 1);

    Pokemon p1 = {25, "Pikachu", "Electrico", 55};
    Pokemon p2 = {143, "Snorlax", "Normal", 110};
    agregarElemento(&origen, &p1);
    agregarElemento(&origen, &p2);

    /* Guardar CSV y recargar en un nuevo conjunto */
    assert(guardarPokemones(archivo_prueba, &origen) == 2);

    Conjunto destino;
    assert(inicializarConjunto(&destino, 1, sizeof(Pokemon), compararPokemones) == 1);
    assert(cargarPokemones(archivo_prueba, &destino) == 2);
    assert(destino.cantidad == 2);
    assert(((Pokemon *)obtenerElemento(&destino, 1))->ataque_base == 110);

    /* Caso límite: archivo inexistente */
    assert(cargarPokemones("no_existe_este_archivo.csv", &destino) == -1);

    /* Caso límite: ataque negativo */
    FILE *f = fopen(archivo_invalido, "w");
    assert(f != NULL);
    fprintf(f, "id,nombre,tipo,ataque_base\n");
    fprintf(f, "10,Caterpie,Bicho,-5\n");
    fclose(f);
    assert(cargarPokemones(archivo_invalido, &destino) == -1);
    assert(destino.cantidad == 2);

    /* Caso límite: cabecera incorrecta */
    f = fopen(archivo_invalido, "w");
    assert(f != NULL);
    fprintf(f, "numero,nombre,tipo,ataque\n");
    fprintf(f, "10,Caterpie,Bicho,30\n");
    fclose(f);
    assert(cargarPokemones(archivo_invalido, &destino) == -1);
    assert(destino.cantidad == 2);

    /* Caso límite: ID duplicado dentro del CSV */
    f = fopen(archivo_invalido, "w");
    assert(f != NULL);
    fprintf(f, "id,nombre,tipo,ataque_base\n");
    fprintf(f, "10,Caterpie,Bicho,30\n");
    fprintf(f, "10,Metapod,Bicho,20\n");
    fclose(f);
    assert(cargarPokemones(archivo_invalido, &destino) == -1);
    assert(destino.cantidad == 2);

    /* Caso límite: entero fuera de rango (overflow de int) */
    f = fopen(archivo_invalido, "w");
    assert(f != NULL);
    fprintf(f, "id,nombre,tipo,ataque_base\n");
    fprintf(f, "999999999999999999,MissingNo,Normal,50\n");
    fclose(f);
    assert(cargarPokemones(archivo_invalido, &destino) == -1);
    assert(destino.cantidad == 2);

    /* Limpiar archivos temporales y memoria */
    remove(archivo_prueba);
    remove(archivo_invalido);
    vaciarConjunto(&origen);
    vaciarConjunto(&destino);
}

int main(void) {
    probar_inicializacion_y_limites();
    probar_agregar_duplicados_y_redimension();
    probar_ordenamiento_y_busqueda_binaria();
    probar_dominio_pokemon();
    probar_reemplazar_y_eliminar();
    probar_operaciones_conjuntos();
    probar_persistencia_csv();

    printf("Todas las pruebas unitarias pasaron correctamente.\n");
    return EXIT_SUCCESS;
}