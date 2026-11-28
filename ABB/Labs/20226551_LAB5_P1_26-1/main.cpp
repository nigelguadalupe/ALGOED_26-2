#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

void pasaPila(Pila &pilaOrigen, Pila &pilaDestino) {

    if ( esPilaVacia(pilaOrigen)) return;

    ElementoPila elemento = desapilar(pilaOrigen);

    pasaPila(pilaOrigen,pilaDestino);

    apilar(pilaDestino,elemento);
}


//ZigZagOrder -> Analogo a Recorrido por amplitud

void zigZagOrder(ArbolBinarioBusqueda &arbol) {


    int nivel = 1;

    //Booleano que indican la direccion del recorrido en zigzag

    bool izquierdaDerecha = true;

    Pila pilaActual;
    Pila pilaSiguiente;

    construir(pilaActual);
    construir(pilaSiguiente);

    ElementoPila elementoPila, elementoPilaSiguiente;

    elementoPila.elemento = arbol.raiz;

    apilar(pilaActual, elementoPila);

    //2 whiles para el actual y para el siguiente

    while (not esPilaVacia(pilaActual)) {

        cout << "Nivel " << nivel << " : ";

        izquierdaDerecha = not izquierdaDerecha;

        while (not esPilaVacia(pilaActual)) {

            elementoPila = desapilar(pilaActual);

            cout << elementoPila.elemento->elemento.numero << " ";

            if (not izquierdaDerecha) { // si se lee derecha izquierda -> apilamos izquierda - derecha
                if (elementoPila.elemento->izquierda != nullptr) {
                    elementoPilaSiguiente.elemento = elementoPila.elemento->izquierda;
                    apilar(pilaSiguiente, elementoPilaSiguiente);
                }

                if (elementoPila.elemento->derecha != nullptr) {
                    elementoPilaSiguiente.elemento = elementoPila.elemento->derecha;
                    apilar(pilaSiguiente, elementoPilaSiguiente);
                }

            } else {

                //Si se lee izquierda - derecha -> apilamos derecha - izquierda

                if (elementoPila.elemento->derecha != nullptr) {
                    elementoPilaSiguiente.elemento = elementoPila.elemento->derecha;
                    apilar(pilaSiguiente, elementoPilaSiguiente);
                }
                if (elementoPila.elemento->izquierda != nullptr) {
                    elementoPilaSiguiente.elemento = elementoPila.elemento->izquierda;
                    apilar(pilaSiguiente, elementoPilaSiguiente);
                }
            }
        }

        cout << endl;
        //Pasa pila

        pasaPila(pilaSiguiente, pilaActual);

        nivel++;
    }
}

// Estrategia: recorrido por amplitud con 2 pilas (actual y siguiente). El sentido cambia en cada nivel:
// apilo los hijos en el orden contrario al sentido de lectura para que el siguiente nivel salga invertido.
// pasaPila traslada el nivel siguiente a la pila actual sin alterar su orden.

int main() {
    ArbolBinarioBusqueda arbolito;
    construir(arbolito);
    int arr[]{9, 4, 14, 1, 6, 11, 16, 19};

    int n = sizeof(arr) / sizeof(arr[0]);

    ElementoArbolBinarioBusqueda elemento;

    for (int i = 0; i < n; i++) {
        elemento.numero = arr[i];

        insertar(arbolito, elemento);
    }

    zigZagOrder(arbolito);

    return 0;
}
