#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/ElementoPila.h"

NodoArbolBinarioBusqueda* buscarIterativo(ArbolBinarioBusqueda&arbolitoBB,int fecha) {

    NodoArbolBinarioBusqueda * nodo = arbolitoBB.raiz;

    if (nodo == nullptr) return nullptr;

    while (nodo != nullptr) {

        if (nodo->elemento.fecha == fecha) return nodo;
        else if (nodo->elemento.fecha > fecha) nodo = nodo->izquierda;
        else nodo = nodo->derecha;
    }

    return nullptr;

}

void imprimirReporte(ArbolBinarioBusqueda&arbolitoBB) {

    NodoArbolBinarioBusqueda *punteroArbol = arbolitoBB.raiz;

    Pila pilaAux;

    ElementoPila elementoAux;

    construir(pilaAux);

    while (punteroArbol !=nullptr or not esPilaVacia(pilaAux)) {

        while (punteroArbol != nullptr) {

            elementoAux.fecha = punteroArbol->elemento.fecha;

            apilar(pilaAux,elementoAux);

            punteroArbol = punteroArbol->derecha;
        }

        elementoAux = desapilar(pilaAux);

        NodoArbolBinarioBusqueda *nodo = buscarIterativo(arbolitoBB,elementoAux.fecha);

        imprimirNodo(nodo);

        punteroArbol = nodo->izquierda;

    }

}

// Estrategia: inorden espejado (derecha, raíz, izquierda) con una pila que solo guarda
// datos (la fecha). Con la fecha desapilada recupero el nodo con buscarIterativo para
// imprimirlo y seguir por su izquierda.

int main() {

    ArbolBinarioBusqueda arbolitoBB;

    construir(arbolitoBB);

    ElementoArbolBinarioBusqueda elemento[] {
        {2018,100},
        {2011,150},{2022,50},
        {2010,175},{2017,25},{2019,125},
        {2023,200},{2020,75}
    };

    int n = sizeof(elemento)/sizeof(elemento[0]);

    for (int i=0;i<n;i++) {

        ingresa_lote(arbolitoBB,elemento[i]);

    }

    //Parte a

    recorrerPostOrden(arbolitoBB);
    cout << endl;
    ingresa_lote(arbolitoBB,{2018,100});
    ingresa_lote(arbolitoBB,{2011,150});
    ingresa_lote(arbolitoBB,{2013,9});
    recorrerPostOrden(arbolitoBB);

    //Parte b
    cout << endl;
    imprimirReporte(arbolitoBB);



    return 0;
}
