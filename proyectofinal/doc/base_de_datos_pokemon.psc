	Algoritmo base_de_datos_pokemon
		dimension ids[100]
		entero ids
		cadena nombres
		cadena tipos
		entero ataques
		entero cantidad = 0
		entero opciones
		entero exito
		
		Escribir "Hola, bienvenido al catalogo de pokemones, aqui encontraras todo lo que quieres saber de tus pokemones favoritos"
		Escribir "que necesitas hoy? "
		Escribir "opcion 1 registrar nuevo"
		Escribir "opcion 2 buscar existente"
		leer opciones
		Si opciones = 1  Entonces
			escribir "quisiste registrar un pokemon nuevo"
			
		SiNo
			Si opciones = 2 Entonces
				Escribir "quieres buscar un pokemon ya regisstrado"
			SiNo
				escribir "introduce una opcion valida"
			Fin Si
		Fin Si
		
		
	FinAlgoritmo
