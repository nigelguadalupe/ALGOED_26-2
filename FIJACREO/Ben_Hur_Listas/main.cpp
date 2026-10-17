#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"

void reordenarLista(Lista&lista) {

    NodoLista * recorrido = lista.inicio;
    //Necesitaremos punteros para los pares e impares
    NodoLista *ptrParInicio = nullptr;
    NodoLista *ptrParFin = nullptr;

    NodoLista *ptrImparInicio = nullptr;
    NodoLista *ptrImparFin = nullptr;

    while (recorrido!=nullptr) {

        //Si es par entonces se cumple lo siguiente
        //Se insertará en el orden de llegada
        if (recorrido->elemento.codigo%2==0) {
            //Validamos si es el primer o ultimo nodo
            if (ptrParFin == nullptr) {
                ptrParInicio = recorrido;
                ptrParFin = recorrido;
            }else {
                ptrParFin->siguiente = recorrido;
                ptrParFin = recorrido;
            }
        }else {
            //Si no es par entonces es impar
            if (ptrImparFin == nullptr) {

                ptrImparInicio = recorrido;
                ptrImparFin = recorrido;
            }else {
                ptrImparFin->siguiente = recorrido;
                ptrImparFin = recorrido;
            }
        }

        recorrido = recorrido->siguiente;
    }
    //Actualizamos los punteros, o sea hacemos las conexiones

    //Si solo hay impares
    if (ptrParInicio == nullptr and ptrParFin == nullptr) {
        lista.inicio = ptrImparInicio;
        ptrImparFin->siguiente = nullptr;
    }else if (ptrImparInicio == nullptr and ptrImparFin == nullptr) {
        lista.inicio = ptrParInicio;
        ptrParFin->siguiente = nullptr;
    }else { // Una mezcla de estos punteros
        lista.inicio = ptrParInicio;
        ptrParFin->siguiente = ptrImparInicio;
        ptrImparFin->siguiente = nullptr;
    }
}

int main() {

    Lista listaCuadrigas;

    construir(listaCuadrigas);

    insertarAlFinal(listaCuadrigas,{17});
    insertarAlFinal(listaCuadrigas,{4});
    insertarAlFinal(listaCuadrigas,{12});
    insertarAlFinal(listaCuadrigas,{7});

    imprimir(listaCuadrigas);

    reordenarLista(listaCuadrigas);

    imprimir(listaCuadrigas);

    return 0;
}