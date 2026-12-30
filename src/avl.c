/**
 * @file avl.c
 * @brief Funciones de arboles AVL de salas
 *
 * Cada nodo del árbol guarda una sala y sus dos hijos. El orden lo da el
 * ID: en el subárbol izquierdo de un nodo están las salas de menor ID
 * y en el derecho las de mayor ID, por lo que no puede haber dos salas con
 * el mismo ID.
 *
 * Un árbol vacío es un puntero nulo. Por eso las funciones que pueden cambiar
 * la raíz (AVL_Insertar_Nodo y AVL_Borrar_Arbol) retornan el árbol resultante y se
 * usan siempre de la forma AVL = AVL_Insertar_Nodo(S, AVL).
*/

#include "avl.h"
#include "salas.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>

//==============================================================================
//        FUNCIONES DE INICIALIZACION
//==============================================================================

/**
 * @brief Inserta una sala en el AVL, segun su ID
 *
 * Una sala de menor ID que el del nodo actual se inserta a la izquierda y
 * una de mayor ID a la derecha. El árbol pasa a ser el dueño de los strings de
 * la sala, por lo que quien llama nunca debe liberarla después de insertarla.
 *
 * No se permiten IDs repetidas: si ya existe una sala con la misma ID se
 * imprime "Error" y se libera la sala entregada. Lo mismo ocurre si no hay
 * memoria para el nodo. Si la sala es inválida (al menos un miembro string en
 * NULL, es decir, un Crear_Sala fallido) se imprime "Error" y el árbol queda
 * intacto.
 *
 * Al insertar el nodo, es posible que se rote el arbol para mantener el
 * balance de cada nodo entre -1 y 1.
 *
 * @param S Sala a insertar
 * @param T AVL donde se debe insertar la sala
 * @return arbol_de_busqueda Referencia al AVL con la sala insertada
 */
arbol_de_busqueda AVL_Insertar_Nodo(sala S, arbol_de_busqueda T)
{
	int balance;
	int balance_hijo;

	if(S.nombre == NULL || S.descripcion == NULL || S.tipo == NULL || S.tesoro == NULL || S.enemigo == NULL)
	{
		printf("Error de AVL_Insertar_Nodo: Al menos un miembro string de la sala nulo\n");
		return T;
	}

	if(T == NULL) // Inserta el elemento en la posicion disponible si es NULL.
	{
		T = malloc(sizeof(struct nodo));
		if(T == NULL)
		{
			printf("Out of memory!\n");
			Liberar_Sala(S);
			return T;
		}
		T->sala = S;
		T->izquierdo = NULL;
		T->derecho = NULL;
		T->altura = AVL_Mayor(AVL_Altura(T->izquierdo), AVL_Altura(T->derecho)) + 1;
	}

	else if(S.id == AVL_Obtener_ID_Por_Posicion(T))
	{
		printf("Error de AVL_Insertar_Nodo: El ID comparado es igual al de la sala al ingresar\n");
		Liberar_Sala(S);
		return T;
	}

	else if(S.id > AVL_Obtener_ID_Por_Posicion(T))
	{
		T->derecho = AVL_Insertar_Nodo(S, T->derecho);
	}
	else
	{
		T->izquierdo = AVL_Insertar_Nodo(S, T->izquierdo);
	}

	// Actualizar la altura del nodo actual si es que se logro insertar el nodo. 
	T->altura = AVL_Mayor(AVL_Altura(T->izquierdo), AVL_Altura(T->derecho)) + 1;

	// Calcular balance en caso que se deba rotar el arbol.
	balance = AVL_Altura(T->izquierdo) - AVL_Altura(T->derecho);
	if(balance < -1)
	{
		int hijo = T->derecho->sala.id;
		printf("hijo: %d\n", hijo);
		balance_hijo = AVL_Altura(T->derecho->izquierdo) - AVL_Altura(T->derecho->derecho);
		if(AVL_Signo(balance) == AVL_Signo(balance_hijo))
		{
			printf("ID %d, rotacion simple c/ derecha\n", T->sala.id);
			T = AVL_Rotacion_Simple_Con_Derecha(T);
		}
		else
		{
			printf("ID %d, rotacion doble c/ derecha\n", T->sala.id);
			T = AVL_Rotacion_Doble_Con_Derecha(T);
		}
	}
	else if(balance > 1)
	{
		int hijo = T->izquierdo->sala.id;
		printf("hijo: %d\n", hijo);
		balance_hijo = AVL_Altura(T->izquierdo->izquierdo) - AVL_Altura(T->izquierdo->derecho);
		if(AVL_Signo(balance) == AVL_Signo(balance_hijo))
		{
			printf("ID %d, rotacion simple c/ izquierda\n", T->sala.id);
			T = AVL_Rotacion_Simple_Con_Izquierda(T);
		}
		else
		{
			printf("ID %d, rotacion doble c/ izquierda\n", T->sala.id);
			T = AVL_Rotacion_Doble_Con_Izquierda(T);
		}
	}
	return T;
}

/**
 * @brief Carga en el AVL las habitaciones visibles de "mazmorra.txt".
 *
 * Si no se encuentra exactamente una sala de tipo INICIO, se indica error y
 * termina el programa. v
 * Si se encuentran salas con IDs repetidos, se conserva unicamente la
 * primera sala cargada. v
 * Si la sala es inválida (al menos un miembro string en v
 * NULL, es decir, un Crear_Sala fallido) se imprime "Error" y el árbol queda
 * intacto. v
 *
 * @param S Sala a insertar
 * @param T AVL donde se debe insertar la sala
 * @return arbol_de_busqueda Referencia al AVL con la salas insertadas
 */
arbol_de_busqueda AVL_Cargar_Habitaciones_Visibles(arbol_de_busqueda T)
{
	FILE* archivo;
	int leer;
	int cont_salas = 0;
	char caracter;
	int num_salas_inicio = 0;
	//char string[10];

	// Variables para grabar los valores leidos de mazmorras.txt, y luego copiar en una sala individual.
	int id_sala;
	char nombre_sala[21];
	char descripcion_sala[50];
	char tipo_sala[11];
	char tesoro_sala[50];
	char enemigo_sala[50];
	char oculta_sala;

	archivo = fopen("mazmorra.txt", "r");
	if(archivo == NULL)
	{
		printf("Error de AVL_Cargar_Habitaciones_Visibles: No se pudo abrir mazmorra.txt\n");
		return T;
	}

	// Saltar las lineas de formato
	for(int i = 0; i < 3; i++)
	{
		do
		{
			caracter = fgetc(archivo);
		}
		while(caracter != '\n');
	}

	/*caracter = fgetc(archivo);
	fseek(archivo, -1, SEEK_CUR);
	fgets(string, 10, archivo);
	printf("%s", string);*/

	while((caracter = fgetc(archivo)) != '#')
	{
		fseek(archivo, -1, SEEK_CUR);
		printf("oliwi\n");
		leer = fscanf(archivo, "%d|%20[^|]|%49[^|]|%10[^|]|%49[^|]|%49[^|]|%c", &id_sala, nombre_sala, descripcion_sala, 
								tipo_sala, tesoro_sala, enemigo_sala, &oculta_sala);
		printf("%d\n", leer);
		if(leer == 7)
		{
			cont_salas++;
		}
		if(leer != 7 && !feof(archivo))
		{
			printf("Error de AVL_Cargar_Habitaciones_Visibles: Formato de archivo incorrecto\n");
			return T;
		}
		if(ferror(archivo))
		{
			printf("Error de AVL_Cargar_Habitaciones_Visibles: Error al leer el archivo\n");
			return T;
		}

		if(strcmp(tipo_sala, "INICIO") == 0)
		{
			num_salas_inicio++;
		}

		T = AVL_Insertar_Nodo(Crear_Sala(id_sala, nombre_sala, descripcion_sala, tipo_sala, 
			tesoro_sala, enemigo_sala, oculta_sala), T);

		// Mover el cursor hasta la siguiente linea
		do
		{
			caracter = fgetc(archivo);
		}
		while(caracter != '\n');
	}

	if(num_salas_inicio != 1)
	{
		printf("Error de AVL_Cargar_Habitaciones_Visibles: Numero de salas de inicio disinto de 1\n");
		printf("(Salas INICIO cargadas: %d)\n", num_salas_inicio);
		printf("Terminando...\n");
		sleep(2);
		exit(EXIT_FAILURE);
	}

	printf("%d salas cargadas.\n", cont_salas);

	printf("Debug:\n");
	AVL_Imprimir_Inorder(T);

	fclose(archivo);

	return T;
}

//==============================================================================
//        FUNCIONES DE BÚSQUEDA
//==============================================================================

/**
 * @brief Busca en el AVL la sala que tenga un ID determinado
 *
 * En cada nodo se compara el ID buscado con el del nodo y se sigue por el
 * subárbol izquierdo (si es menor) o por el derecho (si es mayor), descartando
 * el otro. Se retorna el nodo que contiene la sala, no una copia.
 *
 * Si no existe una sala con ese ID, o el árbol está vacío, se imprime
 * un aviso con el ID buscado y se retorna un puntero nulo.
 *
 * @param id ID de la sala a buscar
 * @param T AVL donde se busca
 * @return posicion Nodo que contiene la sala, o NULL si no se encuentra
 */
posicion AVL_Buscar(int id, arbol_de_busqueda T)
{
	if(T == NULL)
	{
		printf("Error de AVL_Buscar: Arbol vacio o producto de precio %d no encontrado\n", id);
		return T;
	}

	// Caso de no haber encontrado el nodo
	// (haber llegado hasta el final y no coincide el ID)
	if(!T->izquierdo && !T->derecho && AVL_Obtener_ID_Por_Posicion(T) != id)
	{
		printf("Error de AVL_Buscar: Sala de ID %d no encontrada\n", id);
		return NULL;
	}
	if(AVL_Obtener_ID_Por_Posicion(T) == id)
	{
		return T;
	}
	else if(id < AVL_Obtener_ID_Por_Posicion(T))
	{
		return AVL_Buscar(id, T->izquierdo);
	}
	else
	{
		return AVL_Buscar(id, T->derecho);
	}
}

/**
 * @brief Busca la sala de menor ID del AVL
 *
 * La de menor ID es siempre el nodo que queda más a la izquierda. Si el árbol
 * está vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T AVL donde se busca
 * @return posicion Nodo con la sala de menor ID, o NULL si el árbol está vacío
 */
posicion AVL_Buscar_Minimo(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		printf("Error de AVL_Buscar_Minimo: Arbol vacio\n");
		return T;
	}

	// Caso de haber llegado hasta el final izquierdo
	if(!T->izquierdo)
	{
		return T;
	}
	else
	{
		return AVL_Buscar_Minimo(T->izquierdo);
	}
}

/**
 * @brief Busca la sala de mayor ID del AVL
 *
 * La de mayor ID es siempre el nodo que queda más a la derecha. Si el árbol está
 * vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T AVL donde se busca
 * @return posicion Nodo con la sala de mayor ID, o NULL si el árbol está vacío
 */
posicion AVL_Buscar_Maximo(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		printf("Error de AVL_Buscar_Maximo: Arbol vacio\n");
		return T;
	}

	// Caso de haber llegado hasta el final derecho
	if(!T->derecho)
	{
		return T;
	}
	else
	{
		return AVL_Buscar_Maximo(T->derecho);
	}
}

//==============================================================================
//        FUNCIONES DE RECORRIDO
//==============================================================================

/**
 * @brief Imprime el AVL en preorder (raíz, izquierda, derecha)
 *
 * Se imprime la raiz del arbol, luego el subarbol izquierdo, y finalmente el
 * subarbol derecho. Se imprime una línea por sala, con el formato
 * "nombre [ID]". Si el árbol está vacío no se imprime nada.
 *
 * @param T AVL a imprimir
 */
void AVL_Imprimir_Preorder(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		return;
	}
	printf("%s, [%d]\n", T->sala.nombre, T->sala.id);
	AVL_Imprimir_Preorder(T->izquierdo);
	AVL_Imprimir_Preorder(T->derecho);
}

/**
 * @brief Imprime el AVL en inorder (izquierda, raíz, derecha)
 *
 * Las salas salen ordenados de menor a mayor ID. Se imprime una línea
 * por sala, con el formato "nombre [ID]". Si el árbol está vacío no se
 * imprime nada.
 *
 * @param T AVL a imprimir
 */
void AVL_Imprimir_Inorder(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		return;
	}
	AVL_Imprimir_Inorder(T->izquierdo);
	printf("ID: %d\nAltura: %d\n-----------\n", T->sala.id, T->altura);
	//printf("%s, [%d]\n", T->sala.nombre, T->sala.id);
	//Imprimir_Sala(T->sala);
	AVL_Imprimir_Inorder(T->derecho);
}

/**
 * @brief Imprime el AVL en postorder (izquierda, derecha, raíz)
 *
 * Se imprime el subarbol izquierdo, luego el subarbol derecho, y finalmente la
 * raiz del arbol. Se imprime una línea por sala, con el formato
 * "nombre [ID]". Si el árbol está vacío no se imprime nada.
 *
 * @param T AVL a imprimir
 */
void AVL_Imprimir_Postorder(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		return;
	}
	AVL_Imprimir_Postorder(T->izquierdo);
	AVL_Imprimir_Postorder(T->derecho);
	printf("%s, [%d]\n", T->sala.nombre, T->sala.id);
}

//==============================================================================
//        FUNCIONES DE ELIMINACIÓN
//==============================================================================

/**
 * @brief Elimina el nodo del AVL con el ID indicado.
 *
 * Se libera la memoria del nodo y su sala con el ID dado. Rota el arbol si es
 * necesario.
 *
 * @param T AVL a eliminar un nodo
 * @param price Precio del producto a eliminar
 * @return El AVL en donde se elimino la sala, NULL si es que no esta
 * inicializado
 */
arbol_de_busqueda AVL_Borrar_Por_ID(int id, arbol_de_busqueda T)
{
	int balance;
	int balance_hijo;

	if(T == NULL)
	{
		printf("Error de AVL_Borrar_Por_ID: Arbol nulo o sala de ID %d ausente\n", id);
		return T;
	}

	if(id < T->sala.id)
	{
		T->izquierdo = AVL_Borrar_Por_ID(id, T->izquierdo);
	}
	else if(id > T->sala.id)
	{
		T->derecho = AVL_Borrar_Por_ID(id, T->derecho);
	}
	else
    {
        if(T->izquierdo == NULL || T->derecho == NULL) // Caso de 0 o 1 hijo:
        {
            arbol_de_busqueda hijo = (T->izquierdo != NULL) ? T->izquierdo : T->derecho;
            Liberar_Sala(T->sala);
            free(T);
            return hijo;
        }

        // Caso de 2 hijos: Reemplazar por el sucesor
        posicion min = AVL_Buscar_Minimo(T->derecho);
        sala copia = Crear_Sala(min->sala.id, min->sala.nombre, min->sala.descripcion, min->sala.tipo,
								min->sala.tesoro, min->sala.enemigo, min->sala.oculta);
        if(copia.nombre == NULL)
		{
			return T; // sin memoria: no tocar el árbol
		}
        Liberar_Sala(T->sala);
        T->sala = copia;
        T->derecho = AVL_Borrar_Por_ID(copia.id, T->derecho);
    }

	// Actualizar la altura del nodo actual si es que se logro borrar el nodo. 
	T->altura = AVL_Mayor(AVL_Altura(T->izquierdo), AVL_Altura(T->derecho)) + 1;

	// Calcular balance en caso que se deba rotar el arbol.
	balance = AVL_Altura(T->izquierdo) - AVL_Altura(T->derecho);
	if(balance < -1)
	{
		balance_hijo = AVL_Altura(T->derecho->izquierdo) - AVL_Altura(T->derecho->derecho);
		if(AVL_Signo(balance) == AVL_Signo(balance_hijo) || AVL_Signo(balance_hijo) == 0)
		{
			printf("ID %d, rotacion simple c/ derecha\n", T->sala.id);
			T = AVL_Rotacion_Simple_Con_Derecha(T);
		}
		else
		{
			printf("ID %d, rotacion doble c/ derecha\n", T->sala.id);
			T = AVL_Rotacion_Doble_Con_Derecha(T);
		}
	}
	else if(balance > 1)
	{
		balance_hijo = AVL_Altura(T->izquierdo->izquierdo) - AVL_Altura(T->izquierdo->derecho);
		if(AVL_Signo(balance) == AVL_Signo(balance_hijo) || AVL_Signo(balance_hijo) == 0)
		{
			printf("ID %d, rotacion simple c/ izquierda\n", T->sala.id);
			T = AVL_Rotacion_Simple_Con_Izquierda(T);
		}
		else
		{
			printf("ID %d, rotacion doble c/ izquierda\n", T->sala.id);
			T = AVL_Rotacion_Doble_Con_Izquierda(T);
		}
	}

    return T;
}

/**
 * @brief Elimina todos los nodos del AVL
 *
 * Se libera la memoria de todas las salas y nodos. Los nodos se liberan
 * en postorder (primero los dos subárboles y al final la raíz), porque si se
 * liberara la raíz primero se perdería el acceso a sus hijos. Después de
 * llamarla, T deja de ser válido, por lo que se debe asignar el valor
 * retornado: AVL = AVL_Borrar_Arbol(AVL).
 *
 * @param T AVL a eliminar
 * @return arbol_de_busqueda Siempre NULL (el árbol vacío)
 */
arbol_de_busqueda AVL_Borrar_Arbol(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		return T;
	}
	T->izquierdo = AVL_Borrar_Arbol(T->izquierdo);
	T->derecho = AVL_Borrar_Arbol(T->derecho);
	Liberar_Sala(T->sala);
	free(T);
	T = NULL;
	return T;
}

//==============================================================================
//        FUNCIONES DE AVL
//==============================================================================

/**
 * @brief Devuelve la altura del arbol/nodo entregado.
 *
 * Si el arbol esta vacio (el nodo no existe/es NULL), retorna -1.
 *
 * @param T Arbol a consultar su altura.
 * @return Altura del arbol, o -1 si esta vacio.
 */
int AVL_Altura(arbol_de_busqueda T)
{
	if(T == NULL)
	{
		return -1;
	}
	return T->altura;
}

/**
 * @brief Convierte el nodo a hijo izquierdo de su hijo derecho.
 *
 * El hijo izquierdo del hijo derecho pasa a ser hijo derecho del nodo
 * entregado.
 *
 * @param A Nodo a rotar.
 * @return Hijo derecho, ahora padre del nodo entregado.
 */
posicion AVL_Rotacion_Simple_Con_Derecha(posicion A)
{
	posicion B; // Sostiene el hijo para no perderlo en la rotacion.

	B = A->derecho;

	A->derecho = B->izquierdo;
	B->izquierdo = A;

	A->altura = AVL_Mayor(AVL_Altura(A->izquierdo), AVL_Altura(A->derecho)) + 1;
	B->altura = AVL_Mayor(A->altura, AVL_Altura(B->derecho)) + 1;

	return B;
}

/**
 * @brief Convierte el nodo a hijo derecho de su hijo izquierdo.
 *
 * El hijo derecho del hijo izquierdo pasa a ser hijo izquierdo del nodo
 * entregado.
 *
 * @param A Nodo a rotar.
 * @return Hijo izquierdo, ahora padre del nodo entregado.
 */
posicion AVL_Rotacion_Simple_Con_Izquierda(posicion A)
{
	posicion B; // Sostiene el hijo para no perderlo en la rotacion.

	B = A->izquierdo;

	A->izquierdo = B->derecho;
	B->derecho = A;

	A->altura = AVL_Mayor(AVL_Altura(A->izquierdo), AVL_Altura(A->derecho)) + 1;
	B->altura = AVL_Mayor(AVL_Altura(B->izquierdo), A->altura) + 1;

	return B;
}

/**
 * @brief Rota con derecha el hijo izquierdo del nodo entregado, y rota con
 * izquierda el primer nodo entregado.
 *
 * @param A Nodo a rotar.
 * @return El nodo entregado rotado con izquierda.
 */
posicion AVL_Rotacion_Doble_Con_Izquierda(posicion A)
{
	A->izquierdo = AVL_Rotacion_Simple_Con_Derecha(A->izquierdo);

	return AVL_Rotacion_Simple_Con_Izquierda(A);
}

/**
 * @brief Rota con izquierda el hijo derecho del nodo entregado, y rota con
 * dercha el primer nodo entregado.
 *
 * @param A Nodo a rotar.
 * @return El nodo entregado rotado con derecha.
 */
posicion AVL_Rotacion_Doble_Con_Derecha(posicion A)
{
	A->derecho = AVL_Rotacion_Simple_Con_Izquierda(A->derecho);

	return AVL_Rotacion_Simple_Con_Derecha(A);
}

//==============================================================================
//        FUNCIONES AUXILIARES
//==============================================================================

/**
 * @brief Devuelve el ID de la sala que está en una posición del AVL
 *
 * Si la posición es nula se imprime "Error" y se retorna -1.
 *
 * @param P Posición (nodo) del AVL
 * @return int ID de la sala, o -1 si la posición es nula
 */
int AVL_Obtener_ID_Por_Posicion(posicion P)
{
	if(P == NULL)
	{
		printf("Error al obtener el ID de la sala\n");
		return -1;
	}
	return P->sala.id;
}

int AVL_Mayor(int izquierdo, int derecho)
{
	// (Se puede retornar la altura de cualquier arbol si son iguales.)
	return izquierdo > derecho ? izquierdo : derecho;
}

int AVL_Signo(int numero)
{
	int absoluto;

	absoluto = abs(numero);
	if(absoluto == 0)
	{
		return absoluto;
	}
	else if(absoluto == numero)
	{
		return 1;
	}
	else
	{
		return -1;
	}
}