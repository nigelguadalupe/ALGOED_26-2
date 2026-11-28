//Fecha:  jueves 30 Octubre 2025 
//Autor: Ana Roncal

#include <iostream>
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"

using namespace std;
/*
 * IMPLEMENTACION DEL TAD ARBOL BINARIO BUSQUEDA
 * ALGORITMIA Y ESTRUCTURA DE DATOS 2025-2
 */

NodoArbolBinarioBusqueda * buscarIterativo(ArbolBinarioBusqueda&arbol, int numero) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    if (nodo == nullptr) return nullptr;

    while (nodo != nullptr) {

        if (nodo->elemento.numero == numero) return nodo;
        else if (nodo->elemento.numero > numero) nodo = nodo->izquierda;
        else nodo = nodo->derecha;
    }

    return nullptr;
}

void recorrerAmplitud(ArbolBinarioBusqueda&arbol) {

    if (arbol.raiz == nullptr) return;

    Cola cola;
    construir(cola);

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    ElementoCola elementoCola;
    elementoCola.nodoArbol = nodo;

    encolar(cola,elementoCola);

    while (not esColaVacia(cola)) {

        ElementoCola desencolado;

        desencolado = desencolar(cola);

        NodoArbolBinarioBusqueda *nodoDesencolado = desencolado.nodoArbol;

        cout <<" "<<nodoDesencolado->elemento.numero<<"  ";

        NodoArbolBinarioBusqueda *nodoBuscar = buscarIterativo(arbol, nodoDesencolado->elemento.numero);

        ElementoCola elementoEncolar;

        if (nodoBuscar->izquierda!=nullptr) {

            elementoEncolar.nodoArbol = nodoBuscar->izquierda;
            encolar(cola,elementoEncolar);
        }

        if (nodoBuscar->derecha!=nullptr) {
            elementoEncolar.nodoArbol = nodoBuscar->derecha;
            encolar(cola,elementoEncolar);
        }
    }
}

void recorrerPostOrdenIterativo(ArbolBinarioBusqueda &arbol) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    NodoArbolBinarioBusqueda *anterior = nullptr;

    Pila pila;

    construir(pila);

    while (nodo != nullptr or not esPilaVacia(pila)) {

        if (nodo != nullptr) {

            ElementoPila apilado;
            apilado.nodoArbol = nodo;
            apilar(pila,apilado);
            nodo = nodo->izquierda;

        }else {

            ElementoPila cimaPila = cima(pila);

            NodoArbolBinarioBusqueda *tope = cimaPila.nodoArbol;

            if (tope->derecha != nullptr and tope->derecha != anterior) {

                nodo = tope->derecha;

            }else {

                cout << " "<<tope->elemento.numero<< " ";

                anterior = tope;

                desapilar(pila); // SOLO DESAPILAR CUANDO IMPRIMES

            }
        }
    }
}

// Estrategia: una pila. Bajo por la izquierda apilando cada nodo; al llegar a nullptr desapilo,
// imprimo y paso al hijo derecho (izquierda - raíz - derecha).


//EL EN ORDEN SE DIFERENCIA DEL POST ORDEN PORQUE EN ESTE CASO SI SACAS EL NODO
//EN POST ORDEN NO LO SACAS

void recorrerEnOrdenIterativo(ArbolBinarioBusqueda&arbol) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    //Usamos una pila
    Pila pila;
    construir(pila);

    while (nodo != nullptr or not esPilaVacia(pila)) {

        //Introducimos la raiz
        if (nodo!=nullptr) {

            ElementoPila apilado;

            apilado.nodoArbol = nodo;

            apilar(pila,apilado);

            nodo = nodo->izquierda; // Apilo el nodo y me voy a la izquierda

        }else {

            //Si llegamos a un nullptr desapilamos

            ElementoPila desapilado;

            desapilado = desapilar(pila);

            cout <<"  "<<desapilado.nodoArbol->elemento.numero<<"  ";

            //Imprimo el nodo desapilado

            nodo = desapilado.nodoArbol->derecha;
        }
    }

}

// Estrategia: pila auxiliar. Desapilo un nodo, lo imprimo y apilo primero su hijo derecho y luego
// el izquierdo, para que el izquierdo salga primero (raíz - izquierda - derecha).
void recorrerPreOrdenIterativo(ArbolBinarioBusqueda &arbol) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    Pila pila;
    construir(pila);

    // Solo apilo la raíz si el árbol no está vacío
    if (nodo != nullptr) {
        ElementoPila elementoPila;
        elementoPila.nodoArbol = nodo;
        apilar(pila, elementoPila);
    }

    //Mientras la pila no esta vacia ingresar.
    while (not esPilaVacia(pila)) {

        ElementoPila desapilado = desapilar(pila);

        cout << "   " << desapilado.nodoArbol->elemento.numero << " ";

        //COMO ES UNA PILA ANALIZAMOS Derecha y luego Izquierda

        ElementoPila elementoApilar; // Guarda cada hijo de forma temporal, antes de meter a la pila

        if (desapilado.nodoArbol->derecha != nullptr) {
            elementoApilar.nodoArbol = desapilado.nodoArbol->derecha;
            apilar(pila, elementoApilar);
        }

        if (desapilado.nodoArbol->izquierda != nullptr) {
            elementoApilar.nodoArbol = desapilado.nodoArbol->izquierda;
            apilar(pila, elementoApilar);
        }

    }

}

int main(int argc, char **argv) {

    /* ABB*/
    struct ArbolBinarioBusqueda arbol;
    construir(arbol);

    ElementoArbolBinarioBusqueda datos[] {
                          {10},
                {5},                {20},
        {2},{6},    {15},{25},
                                                            {30}
    };

    int n = sizeof(datos)/sizeof(datos[0]);

    for (int i=0;i<n;i++) {

        insertar(arbol, datos[i]);

    }

    // insertar(arbol, {100});
    // insertar(arbol, {50});
    // insertar(arbol, {150});
    // insertar(arbol, {125});
    // insertar(arbol, {175});
    // insertar(arbol, {200});
    // insertar(arbol, {25});
    // insertar(arbol, {75});

    cout << "Recorrido en preOrden recursivo"<<endl;
    recorrerPreOrden(arbol);
    cout<<endl; // R - I - D

    cout << "Recorrer en preOrden ITERATIVO: " << endl;

    recorrerPreOrdenIterativo(arbol);
    cout<<endl; // R - I - D

    cout << "Recorrido en enOrden recursivo"<<endl;
    recorrerEnOrden(arbol); // I - R - D
    cout<<endl;

    cout << "Recorrido en enOrden ITERATIVO:"<<endl;
    recorrerEnOrdenIterativo(arbol);
    cout<<endl;

    cout << "Recorrido en postOrden recursivo"<<endl;
    recorrerPostOrden(arbol);
    cout << endl;

    cout << "Recorrido en postOrden ITERATIVO"<<endl;
    recorrerPostOrdenIterativo(arbol);
    cout << endl;

    //FALTA EL RECORRIDO POR AMPLITUD
    cout << "Recorrido en AMPLITUD "<<endl;
    recorrerAmplitud(arbol);
    cout << endl;

    return 0;
}