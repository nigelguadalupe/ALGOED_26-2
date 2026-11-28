#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"


NodoArbolBinarioBusqueda * buscarMasAntiguo(ArbolBinarioBusqueda&arbol) {

    NodoArbolBinarioBusqueda *actual = arbol.raiz;

    if (esNodoVacio(actual)) {
        return nullptr;
    }

    while (not esNodoVacio(actual->izquierda)) {

        actual = actual->izquierda;

    }

    return actual;

}

// Estrategia: mientras falte despachar y queden lotes, ubico el lote mas antiguo (nodo mas a la
// izquierda). Si su cantidad alcanza, solo se la resto; si no alcanza (o es justa), resto su cantidad
// a lo pedido y elimino el lote. Si el arbol se queda sin lotes, informo lo que no se pudo despachar.
void despacharIterativo(ArbolBinarioBusqueda &arbol, int cantidadDespachada) {

    while (cantidadDespachada > 0 and not esNodoVacio(arbol.raiz)) {

        NodoArbolBinarioBusqueda *nodoAntiguo = buscarMasAntiguo(arbol);

        if (nodoAntiguo->elemento.cantidad > cantidadDespachada) {

            nodoAntiguo->elemento.cantidad -= cantidadDespachada;
            cantidadDespachada = 0;

        } else {

            cantidadDespachada -= nodoAntiguo->elemento.cantidad;

            ElementoArbolBinarioBusqueda aux = nodoAntiguo->elemento;   // copia antes de borrar el nodo
            eliminar(arbol, aux);
        }
    }

    if (cantidadDespachada > 0)
        cout << "Cantidad que no se logro despachar: " << cantidadDespachada << endl;
}

void insertarIterativo(ArbolBinarioBusqueda &arbol, const ElementoArbolBinarioBusqueda &elemento) {

    if (esNodoVacio(arbol.raiz)) {
        plantarNodoArbolBinario(arbol.raiz,nullptr,elemento,nullptr);
        return;
    }

    NodoArbolBinarioBusqueda *actual = arbol.raiz;

    bool insertado = false;

    while (not insertado) {

        if (elemento.fecha < actual->elemento.fecha) {

            //Verificamos siempre si ese nodo esta vacio o no
            if (esNodoVacio(actual->izquierda)) {
                plantarNodoArbolBinario(actual->izquierda,nullptr,elemento,nullptr);
                insertado = true;
            }else {
                actual = actual->izquierda;
            }
        }else if (elemento.fecha > actual->elemento.fecha) {

            //Verificamos siempre si ese nodo esta vacio o no
            if (esNodoVacio(actual->derecha)) {

                plantarNodoArbolBinario(actual->derecha,nullptr,elemento,nullptr);
                insertado = true;
            }else {
                actual = actual->derecha;
            }

        }else { //Entonces ya se encuentra insertado
            cout << "El elemento "<< elemento.fecha << " ya se encuentra en el arbol"<<endl;
            insertado = true; //Clave repetida no hago nada
        }
    }
}

int main() {

    ArbolBinarioBusqueda arbol;

    construir(arbol);

    //inciso A

    insertarIterativo(arbol,{20170620,20});
    insertarIterativo(arbol,{20170810,20});
    insertarIterativo(arbol,{20180211,20});
    insertarIterativo(arbol,{20180409,10});

    //inciso B y C

    int cantidadDespachada;

    cout << "Ingresa cantidad: ";
    cin >> cantidadDespachada;

    despacharIterativo(arbol,cantidadDespachada);

    recorrerEnOrden(arbol);

    return 0;
}
