#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/ElementoPila.h"
#include "BibliotecaPila/funcionesPila.h"

void eliminarDefensas(NodoArbolBinarioBusqueda *nodoSkynerd) {

    Pila pila;

    construir(pila);

    NodoArbolBinarioBusqueda *actual = nodoSkynerd;

    NodoArbolBinarioBusqueda *anterior = nullptr;

    //VAMOS A RELIZAR UN RECORRIDO POST ORDEN ITERATIVO ( IZQ DER NODO )
    //Ya que vamos a eliminar a los hijos de skynerd pero no a este

    while (not esNodoVacio(actual) or not esPilaVacia(pila)) {

        if (actual!=nullptr) {

            ElementoPila elementoPila;

            elementoPila.nodoArbol = actual;

            apilar(pila, elementoPila);

            actual = actual->izquierda;

        }else {

            //MIRO LA CIMA

            ElementoPila elementoPila = cima(pila);

            NodoArbolBinarioBusqueda *tope = elementoPila.nodoArbol;

            //Si DERECHA ES VALIDA ENTONCES ACTUAL SE ACTUALIZA
            if (tope->derecha != nullptr and tope->derecha != anterior) {

                actual = tope->derecha;

            }else{

                if (tope != nodoSkynerd) {

                    cout <<tope->elemento.flag<<"-"<<tope->elemento.numero<<"  ";

                    //eliminamos dicho tope
                    delete tope;

                }else { // Si llegamos al skynerd actualizamos sus hijos a nullptr ( o sea ninguno )

                    nodoSkynerd->izquierda = nullptr;
                    nodoSkynerd->derecha = nullptr;

                }

                anterior = tope;
                desapilar(pila);
            }

        }

    }

}

NodoArbolBinarioBusqueda * recorrerPreOrdenIterativo(ArbolBinarioBusqueda &arbol) {

    Pila pila;

    construir(pila);

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    //Solo apilo la raiz si el arbol no esta vacío
    if (not esNodoVacio(nodo)) {

        ElementoPila elementoPila;

        elementoPila.nodoArbol = nodo;

        apilar(pila,elementoPila);
    }

    //Mientras la pila no sea vacia ingresar
    while (not esPilaVacia(pila)) {

        ElementoPila desapilado = desapilar(pila);

        cout <<desapilado.nodoArbol->elemento.flag<<"-"<<desapilado.nodoArbol->elemento.numero<<"  ";

        //Si es skynerd retornamos el nodo de Skyner
        if (desapilado.nodoArbol->elemento.flag == 'S') {

            return desapilado.nodoArbol;

        }
        //COMO ES UNA PILA, Vamos de Derecha, Izquierda

        ElementoPila elementoApilar;

        if (desapilado.nodoArbol->derecha != nullptr) {

            elementoApilar.nodoArbol = desapilado.nodoArbol->derecha;

            apilar(pila,elementoApilar);

        }

        if (desapilado.nodoArbol->izquierda != nullptr) {

            elementoApilar.nodoArbol = desapilado.nodoArbol->izquierda;
            apilar(pila,elementoApilar);

        }


    }

}

int main() {

    ArbolBinarioBusqueda arbolito;

    construir(arbolito);

    insertar(arbolito,{'N',100});
    insertar(arbolito,{'N',50});
    insertar(arbolito,{'N',150});
    insertar(arbolito,{'N',25});
    insertar(arbolito,{'N',75});
    insertar(arbolito,{'S',125});
    insertar(arbolito,{'N',175});
    insertar(arbolito,{'N',110});
    insertar(arbolito,{'N',140});
    insertar(arbolito,{'N',200});
    insertar(arbolito,{'N',105});
    insertar(arbolito,{'N',115});
    insertar(arbolito,{'N',130});

    //Todo iterativo, recomendación -> hacer un recorrido Post - Orden

    cout << "La salida para este ejemplo para ubicar a SkyNerd sera : "<<endl;

    NodoArbolBinarioBusqueda *nodoSkynerd = recorrerPreOrdenIterativo(arbolito);

    cout << endl;

    cout << "La salida del subarbol a elminar es: "<<endl;

    //Se hace un recorrido tipo post Orden
    eliminarDefensas(nodoSkynerd);

    return 0;
}
