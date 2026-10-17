#include <iostream>

using namespace std;

#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaCola/NodoCola.h"


void insertarDespues(Cola &cola,NodoCola *puntero,NodoCola *nodo) {

    if (puntero == nullptr) { // Insertamos al inicio
        nodo->siguiente = cola.inicio;
        cola.inicio = nodo;
        if (cola.fin == nullptr) cola.fin = nodo;
    }else { // Si hay algo que le sigue
        nodo->siguiente = puntero->siguiente;
        puntero->siguiente = nodo;
        if (cola.fin == puntero) cola.fin = nodo;
    }
}

//Pacientes mayores de 80 años -> tendra la maxima prioridad en la cola de emergencia.
//Niños menores de 10 años -> tiene la segunda prioridad en la cola.
//Pacientes de otras edades -> se colocaran en la parte posterior de la cola.

//EncolarConPrioridad -> Complejidad O(1)

void encolarConPrioridad(Cola&colaPrioridad, ElementoCola&elemento) {

    NodoCola* nuevo;
    nuevo = new NodoCola;
    nuevo->elemento = elemento;
    nuevo->siguiente = nullptr;

    //Identificamos a los mayores de 80 años
    if (elemento.prioridad == 1) {
        //Evaluamos si ya hay o no un nodo
        if (colaPrioridad.mayores!=nullptr) {
            insertarDespues(colaPrioridad,colaPrioridad.mayores,nuevo);
            colaPrioridad.mayores = nuevo;
        }else {
            insertarDespues(colaPrioridad,nullptr,nuevo);
            colaPrioridad.mayores = nuevo;
        }
        return;
    }

    //Pacientes menores de 10 años
    if (elemento.prioridad == 2) {
        if (colaPrioridad.menores!=nullptr) {
            insertarDespues(colaPrioridad,colaPrioridad.menores,nuevo);
            colaPrioridad.menores = nuevo;
        }else if (colaPrioridad.mayores!=nullptr) {//si hay un menor insertamos despues de este
            insertarDespues(colaPrioridad,colaPrioridad.mayores,nuevo);
            colaPrioridad.menores = nuevo;
        }else  { // si no hay menores ni mayores
            insertarDespues(colaPrioridad,nullptr,nuevo);
            colaPrioridad.menores = nuevo;
        }
        return;
    }

    //Los pacientes de otras edades

    if (colaPrioridad.fin == nullptr) {
        colaPrioridad.inicio = nuevo;
        colaPrioridad.fin = nuevo;
    }else {
        colaPrioridad.fin->siguiente = nuevo;
        colaPrioridad.fin = nuevo;
    }

}

int main() {

    Cola colaPrioridad;

    construir(colaPrioridad);

    //Datos de los Pacientes
    ElementoCola elementoPrioridad[] {
        {30,05,1943,"BXQ778",1},
        {20,04,2014,"HRP112",3},
        {26,06,1975,"PRL625",3},
        {22,10,1949,"MKP157",3},
        {13,05,2020,"ARH749",2},
        {14,02,1930,"HRQ931",1}
    };

    int n = sizeof(elementoPrioridad)/sizeof(elementoPrioridad[0]);

    for (int i=0; i<n; i++) {
        encolarConPrioridad(colaPrioridad, elementoPrioridad[i]);
    }

    imprimir(colaPrioridad);

    // while (not esColaVacia(colaPrioridad)) {
    //     cout << desencolar(colaPrioridad).codigoHistorial<<" ";
    // }

    return 0;
}
