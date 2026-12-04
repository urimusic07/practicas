# Catálogo de Especies de Pokémon (Pokédex en C)

**Proyecto final — Introducción a la Ingeniería de Software**  
**Autor:** Molina Fuentes Uri Israel

## ¿Para qué sirve?
Este programa es una base de datos en consola escrita en C para administrar un catálogo de especies de Pokémon. Permite registrar, consultar, modificar, eliminar, ordenar y conservar especies de forma persistente mediante un archivo CSV (`pokemones.csv`), garantizando que no existan registros duplicados por número de Pokédex (`id`).

## ¿Cómo funciona?
Al iniciar, el programa reserva memoria dinámica para un conjunto genérico y carga automáticamente los registros desde `pokemones.csv`, ordenándolos por ID. A través de un menú interactivo en terminal permite realizar las siguientes operaciones:

1. **Agregar Pokémon:** registra una nueva especie validando valores positivos, ausencia de comas y que el ID no esté repetido.
2. **Buscar por ID:** localiza una especie mediante búsqueda binaria sobre el catálogo ordenado.
3. **Buscar por tipo:** filtra y muestra todas las especies de un tipo específico (sin distinguir mayúsculas o minúsculas).
4. **Actualizar ataque base:** modifica el ataque base de un Pokémon existente validando que el nuevo valor sea positivo.
5. **Eliminar Pokémon:** borra una especie por ID y compacta el arreglo manteniendo el orden.
6. **Reemplazar Pokémon:** sustituye una especie por otra sin permitir colisiones de ID.
7. **Mostrar catálogo:** imprime la tabla completa de especies registradas.
8. **Ordenar por ID:** ordena el conjunto de forma ascendente por número de Pokédex (método burbuja).
9. **Ranking por ataque base:** genera una copia temporal ordenada de mayor a menor ataque base sin alterar el orden principal.
10. **Guardar y salir:** sobrescribe `pokemones.csv` con los cambios realizados y libera toda la memoria dinámica reservada.

## Estructura del proyecto
* `conjunto.h` / `conjunto.c`: implementación de un conjunto genérico con memoria dinámica (`calloc`, `realloc`, `malloc`, `free`), aritmética de apuntadores, ordenamiento y búsqueda binaria.
* `pokemones.h` / `pokemones.c`: definición de la estructura `Pokemon` (`id`, `nombre`, `tipo`, `ataque_base`) y sus operaciones de dominio.
* `persistencia.h` / `persistencia.c`: lectura, validación y escritura atómica del archivo `pokemones.csv`.
* `main.c`: interfaz interactiva de línea de comandos.
* `test_catalogo.c`: pruebas unitarias de operaciones principales y casos límite.
* `pokemones.csv`: archivo de datos con formato `id,nombre,tipo,ataque_base`.
* `Makefile`: automatización de compilación y pruebas.

## Compilación y ejecución

Compilar el programa principal:
```bash
make
./pokedex
make test
make clean
