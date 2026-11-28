#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"

void insertarNodo(NodoArbolBinarioBusqueda*&raiz,NodoArbolBinarioBusqueda*&emisor) {

    if (esNodoVacio(raiz)) {

        raiz = emisor;

    }else {
        if (raiz->elemento.fecha > emisor->elemento.fecha) {
            insertarNodo(raiz->izquierda,emisor);
        }else {
            if (raiz->elemento.fecha < emisor->elemento.fecha) {
                insertarNodo(raiz->derecha,emisor);
            }else {

                //CONDICIONES DEL PROBLEMA
                raiz->elemento.cantidad += emisor->elemento.cantidad;

                delete emisor;

            }

        }
    }

}

void fusionarRecursivo(NodoArbolBinarioBusqueda *&nodoDestino,NodoArbolBinarioBusqueda *&nodoEmisor) {

    //CASO BASE
    if (esNodoVacio(nodoEmisor)) return;

    //CASO RECURSIVO

    //Procedemos con las llamadas recursivas
    fusionarRecursivo(nodoDestino,nodoEmisor->izquierda);
    fusionarRecursivo(nodoDestino,nodoEmisor->derecha);

    //Aislar el nodoEmisor
    NodoArbolBinarioBusqueda *nodoActual = nodoEmisor;      // me guardo el nodo en otra variable
    nodoEmisor = nullptr;                                   // vacío esa casilla del emisor
    insertarNodo(nodoDestino, nodoActual);  // el nodo pasa al destino (o se suma y se libera)

}

void fusionar(ArbolBinarioBusqueda &arbolDestino,ArbolBinarioBusqueda&arbolEmisor) {

    fusionarRecursivo(arbolDestino.raiz,arbolEmisor.raiz);
}

void unificar(ArbolBinarioBusqueda&almacen1,ArbolBinarioBusqueda&almacen2) {

    if (numeroNodos(almacen1) > numeroNodos(almacen2)) {
        fusionar(almacen1,almacen2);
    }else {
        fusionar(almacen2,almacen1);
    }

}

void insertarRecursivoNuevo(struct NodoArbolBinarioBusqueda *& raiz, const struct ElementoArbolBinarioBusqueda & elemento){
    if(esNodoVacio(raiz))
        plantarNodoArbolBinario(raiz, nullptr, elemento, nullptr);
    else
        if(raiz->elemento.fecha > elemento.fecha)
            insertarRecursivoNuevo(raiz->izquierda, elemento);
        else
            if(raiz->elemento.fecha < elemento.fecha)
                insertarRecursivoNuevo(raiz->derecha, elemento);
            else
                cout << "El elemento " << elemento.fecha << "Ya se encuentra en el arbol" << endl;
}

void insertarNuevo(struct ArbolBinarioBusqueda & arbol, const struct ElementoArbolBinarioBusqueda & elemento) {
    insertarRecursivoNuevo(arbol.raiz, elemento);
}

// Estrategia: recorro el emisor en postorden; así cada nodo llega a insertarNodo ya sin
// hijos (sus casillas quedaron en nullptr) y se reengancha en el destino sin mover otros nodos.

int main() {

    //PROBLEMA PARA FUSIONAR NODOS EN UN ARBOL

    ArbolBinarioBusqueda arbolEmisor;
    ArbolBinarioBusqueda arbolDestino;

    construir(arbolDestino);
    construir(arbolEmisor);


    insertarNuevo(arbolDestino,{20170620,20});
    insertarNuevo(arbolDestino,{20170810,20});
    insertarNuevo(arbolDestino,{20180211,20});
    insertarNuevo(arbolDestino,{20180409,10});

    insertarNuevo(arbolEmisor,{20170811,5});
    insertarNuevo(arbolEmisor,{20180211,10});
    insertarNuevo(arbolEmisor,{20180410,15});

    cout << endl;
    cout <<"//////////ANTES DE LA FUSION//////////////"<<endl;
    cout << endl;

    cout << "ARBOL DESTINO : (Pre - Orden)" << endl;
    recorrerPreOrden(arbolDestino);
    cout << endl;
    cout << "ARBOL DESTINO : (En - Orden)" << endl;
    recorrerEnOrden(arbolDestino);
    cout<<endl;

    cout << endl;

    cout << "ARBOL EMISOR : (Pre - Orden)" << endl;
    recorrerPreOrden(arbolEmisor);
    cout << endl;
    cout << "ARBOL EMISOR : (En - Orden)" << endl;
    recorrerEnOrden(arbolEmisor);
    cout<<endl;

    //Fusionamos los almacenes

    //PERO CON LA CONDICION DE FUSIONAR EL QUE TIENE MAYOR CANTIDAD DE LOTES ( NODOS )

    cout <<endl;

    cout << "Fusionando arbolitosBBs"<<endl;

    unificar(arbolDestino,arbolEmisor);
    cout << endl;

    cout <<"//////////DESPUES DE LA FUSION//////////////"<<endl;
    cout << "ARBOL DESTINO : (Pre - Orden)" << endl;
    recorrerPreOrden(arbolDestino);
    cout << endl;
    cout << "ARBOL DESTINO : (En - Orden)" << endl;
    recorrerEnOrden(arbolDestino);
    cout<<endl;

    cout << endl;

    cout << "ARBOL EMISOR : (Pre - Orden)" << endl;
    recorrerPreOrden(arbolEmisor);
    cout << endl;
    cout << "ARBOL EMISOR : (En - Orden)" << endl;
    recorrerEnOrden(arbolEmisor);
    cout<<endl;

    return 0;
}
