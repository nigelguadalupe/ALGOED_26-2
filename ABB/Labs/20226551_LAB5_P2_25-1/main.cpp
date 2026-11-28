#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/NodoArbolBinarioBusqueda.h"

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/ElementoPila.h"

void podarHijosUnicos(ArbolBinarioBusqueda &arbol) {

    Pila pila;

    construir(pila);

    NodoArbolBinarioBusqueda *actual = arbol.raiz;

    NodoArbolBinarioBusqueda *ultimo = nullptr;

    while (actual!= nullptr or not esPilaVacia(pila)) {

        if (actual != nullptr) {
            //Almacenamos en la pila

            ElementoPila elementoActual;

            elementoActual.nodoArbol = actual;

            apilar(pila, elementoActual); //Apilo nodos de la izquierda ( IZR DER NOD )

            actual = actual->izquierda; //VOY A LA IZQUIERDA

        }else {
            //VEO LA CIMA DE LA PILA PARA VER
            //Y COMPARAR SU NODO DERECHO

            ElementoPila elementoTope = cima(pila);


            NodoArbolBinarioBusqueda *tope = elementoTope.nodoArbol;

            //SU NODO DERECHA NO ES NULL Y NO FUE AUN VISITADO

            if (tope->derecha != nullptr and tope->derecha != ultimo) {

                actual = tope->derecha;

            }else { //EVALUO EL NODO

                //TIENE HIJO UNICO EN LA IZQUIERDA

                if (tope->izquierda != nullptr and tope->derecha == nullptr) {

                    if (tope->izquierda->izquierda == nullptr and tope->izquierda->derecha == nullptr) {

                        delete tope->izquierda;
                        tope->izquierda = nullptr;
                    }

                }else if (tope->izquierda == nullptr and tope->derecha != nullptr) {

                    //TIENE HIJO UNICO EN LA DERECHA

                    if (tope->derecha->izquierda == nullptr and tope->derecha->derecha == nullptr) {

                        delete tope->derecha;

                        tope->derecha = nullptr;
                    }

                }

                ultimo = tope;

                desapilar(pila);
            }



        }
    }

}

int main() {

    ArbolBinarioBusqueda arbolitoBB;

    construir(arbolitoBB);

    insertar(arbolitoBB,{100});
    insertar(arbolitoBB,{50});
    insertar(arbolitoBB,{150});
    insertar(arbolitoBB,{25});
    insertar(arbolitoBB,{75});
    insertar(arbolitoBB,{125});
    insertar(arbolitoBB,{175});
    insertar(arbolitoBB,{30});
    insertar(arbolitoBB,{200});
    insertar(arbolitoBB,{28});

    cout << "ANTES: "<<endl;
    recorrerPostOrden(arbolitoBB);
    cout << endl;
    podarHijosUnicos(arbolitoBB);

    cout << "DESPUES: "<<endl;
    recorrerPostOrden(arbolitoBB);

    return 0;
}
