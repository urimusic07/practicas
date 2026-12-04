Algoritmo principal
    // 1. Declaración de variables y arreglos (simulación del Conjunto en memoria)
    Definir ids, ataques Como Entero
    Definir nombres, tipos Como Cadena
    Definir cantidad, capacidad, opcion, cargados, guardados Como Entero
    Definir iniciado, salir Como Logico
    
    capacidad <- 100
    Dimension ids[100], nombres[100], tipos[100], ataques[100]
    
    // 2. Fase de inicialización
    iniciado <- inicializarCatalogo(cantidad)
    Si NO iniciado Entonces
        Escribir "Error: No fue posible iniciar la base de datos."
    SiNo
        // 3. Carga inicial desde CSV (simulada) y ordenamiento preventivo
        cargados <- cargarPokemones(ids, nombres, tipos, ataques, cantidad, capacidad)
        Si cargados = -1 Entonces
            Escribir "No fue posible cargar pokemon.csv; el catalogo inicia vacio."
        SiNo
            Escribir "Pokemones cargados: ", cargados
            ordenarCatalogo(ids, nombres, tipos, ataques, cantidad)
        FinSi
        
        // 4. Ciclo principal de interacción
        salir <- Falso
        Mientras NO salir Hacer
            Escribir ""
            Escribir "=== Catalogo de Especies de Pokemon ==="
            Escribir "1. Agregar Pokemon"
            Escribir "2. Buscar Pokemon (Busqueda Binaria)"
            Escribir "3. Eliminar Pokemon"
            Escribir "4. Reemplazar Pokemon"
            Escribir "5. Mostrar catalogo"
            Escribir "6. Ordenar por ID"
            Escribir "7. Guardar y salir"
            Escribir "Opcion: "
            Leer opcion
            
            Segun opcion Hacer
                1:
                    agregarPokemon(ids, nombres, tipos, ataques, cantidad, capacidad)
                    ordenarCatalogo(ids, nombres, tipos, ataques, cantidad)
                2:
                    buscarPokemon(ids, nombres, tipos, ataques, cantidad)
                3:
                    eliminarPokemon(ids, nombres, tipos, ataques, cantidad)
                4:
                    reemplazarPokemon(ids, nombres, tipos, ataques, cantidad)
                    ordenarCatalogo(ids, nombres, tipos, ataques, cantidad)
                5:
                    mostrarPokemones(ids, nombres, tipos, ataques, cantidad)
                6:
                    ordenarCatalogo(ids, nombres, tipos, ataques, cantidad)
                    Escribir "Catalogo ordenado por ID."
                7:
                    salir <- Verdadero
                De Otro Modo:
                    Escribir "Opcion invalida."
            FinSegun
        FinMientras
        
        // 5. Guardado en CSV y liberación de memoria
        guardados <- guardarPokemones(ids, nombres, tipos, ataques, cantidad)
        vaciarCatalogo(cantidad)
        
        Si guardados = -1 Entonces
            Escribir "Error: No fue posible guardar la base de datos."
        SiNo
            Escribir "Pokemones guardados: ", guardados
        FinSi
    FinSi
FinAlgoritmo

// --- Subprocesos temporales para que PSeInt permita ejecutar el flujo ---

SubProceso exito <- inicializarCatalogo(cantidad Por Referencia)
    Definir exito Como Logico
    cantidad <- 0
    exito <- Verdadero
FinSubProceso

SubProceso total <- cargarPokemones(ids, nombres, tipos, ataques, cantidad Por Referencia, capacidad)
    Definir total Como Entero
    // Simulación de lectura de 1 registro inicial desde CSV
    ids[1] <- 25
    nombres[1] <- "Pikachu"
    tipos[1] <- "Electrico"
    ataques[1] <- 55
    cantidad <- 1
    total <- 1
FinSubProceso

SubProceso agregarPokemon(ids, nombres, tipos, ataques, cantidad Por Referencia, capacidad)
    Escribir "[Subproceso Agregar en ejecucion]"
FinSubProceso

SubProceso buscarPokemon(ids, nombres, tipos, ataques, cantidad)
    Escribir "[Subproceso Buscar en ejecucion]"
FinSubProceso

SubProceso eliminarPokemon(ids, nombres, tipos, ataques, cantidad Por Referencia)
    Escribir "[Subproceso Eliminar en ejecucion]"
FinSubProceso

SubProceso reemplazarPokemon(ids, nombres, tipos, ataques, cantidad)
    Escribir "[Subproceso Reemplazar en ejecucion]"
FinSubProceso

SubProceso mostrarPokemones(ids, nombres, tipos, ataques, cantidad)
    Definir i Como Entero
    Si cantidad = 0 Entonces
        Escribir "No hay pokemones registrados."
    SiNo
        Para i <- 1 Hasta cantidad Hacer
            Escribir ids[i], " | ", nombres[i], " | ", tipos[i], " | ", ataques[i]
        FinPara
    FinSi
FinSubProceso

SubProceso ordenarCatalogo(ids, nombres, tipos, ataques, cantidad)
    Escribir "[Subproceso Ordenar por Burbuja en ejecucion]"
FinSubProceso

SubProceso total <- guardarPokemones(ids, nombres, tipos, ataques, cantidad)
    Definir total Como Entero
    total <- cantidad
FinSubProceso

SubProceso vaciarCatalogo(cantidad Por Referencia)
    cantidad <- 0
    Escribir "Memoria dinamica liberada."
FinSubProceso