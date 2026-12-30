/**
 * @file avl.h
 * @brief Cabecera para las funciones de arboles AVL de salas
*/

#ifndef AVL_H
#define AVL_H

#include "salas.h"

typedef struct nodo* puntero_a_nodo;
typedef puntero_a_nodo arbol_de_busqueda;
typedef puntero_a_nodo posicion;

/**
 * @brief Representa un nodo de un AVL
 *
 * El orden del arbol lo da el ID del sala: las salas de ID menor al
 * nodo padre estan en el subarbol izquierdo y las de ID mayor en el
 * derecho.
 */
struct nodo
{
	sala sala;
	puntero_a_nodo izquierdo;
	puntero_a_nodo derecho;
	int altura;
};

//==============================================================================
//        FUNCIONES DE INSERCION E INICIALIZACION
//==============================================================================
arbol_de_busqueda AVL_Insertar_Nodo(sala S, arbol_de_busqueda T);
arbol_de_busqueda AVL_Cargar_Habitaciones_Visibles(arbol_de_busqueda T);

//==============================================================================
//        FUNCIONES DE BUSQUEDA
//==============================================================================
posicion AVL_Buscar(int id, arbol_de_busqueda T);
posicion AVL_Buscar_Minimo(arbol_de_busqueda T);
posicion AVL_Buscar_Maximo(arbol_de_busqueda T);

//==============================================================================
//        FUNCIONES DE RECORRIDO
//==============================================================================
void AVL_Imprimir_Preorder(arbol_de_busqueda T);
void AVL_Imprimir_Inorder(arbol_de_busqueda T);
void AVL_Imprimir_Postorder(arbol_de_busqueda T);

//==============================================================================
//        FUNCIONES DE ELIMINACION
//==============================================================================
arbol_de_busqueda AVL_Borrar_Por_ID(int id, arbol_de_busqueda T);
arbol_de_busqueda AVL_Borrar_Arbol(arbol_de_busqueda T);

//==============================================================================
//        FUNCIONES DE AVL
//==============================================================================
int AVL_Altura(arbol_de_busqueda T);
posicion AVL_Rotacion_Simple_Con_Derecha(posicion A);
posicion AVL_Rotacion_Simple_Con_Izquierda(posicion A);
posicion AVL_Rotacion_Doble_Con_Derecha(posicion A);
posicion AVL_Rotacion_Doble_Con_Izquierda(posicion A);

//==============================================================================
//        FUNCIONES AUXILIARES
//==============================================================================
int AVL_Obtener_ID_Por_Posicion(posicion P);
int AVL_Mayor(int izquierdo, int derecho);
int AVL_Signo(int numero);

#endif
