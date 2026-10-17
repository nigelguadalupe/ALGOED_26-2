#include <cstring>
#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"

void uniendoNodos(Lista&lista1,Lista&lista2) {
    //Aqui uniremos los noditos

    //Estas seran nuestros punteros que formaran nuestra nueva lista
    NodoLista *ptrInicio = nullptr;
    NodoLista *ptrFin = nullptr;

    while (not esListaVacia(lista1) and not esListaVacia(lista2)) {

        //Verificamos si los nodos son o no menores entre si
        if (lista1.inicio->elemento.hora <= lista2.inicio->elemento.hora) {
            //Si cumple es porque el nodo que esta en la lista1 es el menor
            if (ptrInicio ==nullptr) {
                ptrInicio = lista1.inicio;
                ptrFin = lista1.inicio;
            }else {
                ptrFin->siguiente = lista1.inicio;
                ptrFin = lista1.inicio;
            }
            //pasamos al siguiente nodo de la lista1
            lista1.inicio = lista1.inicio->siguiente;

        }else {
            // Si no cumple es porque el menor era lista2

            if (ptrInicio == nullptr) {
                ptrInicio = lista2.inicio;
                ptrFin = lista2.inicio;
            }else {
                ptrFin->siguiente = lista2.inicio;
                ptrFin = lista2.inicio;
            }

            lista2.inicio = lista2.inicio->siguiente;
        }
    }
    //AHORA DEBEMOS VERIFICAR EL CASO UNA DE LAS LISTA SE TERMINA DE ORDENAR PRIMERO, ESO SIGFNICIA QUE LO DEMAS YA ESTA

    //CASO EN EL QUE LA LISTA 1 NO HAYA QUEDADO VACIA
    while (not esListaVacia(lista1)) {
        ptrFin->siguiente = lista1.inicio;
        ptrFin = lista1.inicio;
        lista1.inicio = lista1.inicio->siguiente;
    }

    //CASO EN EL QUE LA LISTA 2 NO HAYA QUEDADO VACIA

    while (not esListaVacia(lista2)) {
        ptrFin->siguiente = lista2.inicio;
        ptrFin = lista2.inicio;
        lista2.inicio = lista2.inicio->siguiente;
    }

    //Actualizamos la lista con los nuevos punteros formados que reordenan nuestra lista
    lista1.inicio = ptrInicio;
    lista1.fin = ptrFin;
}

void fusionarListas(Lista&lista1,Lista&lista2) {

    //Verificamos cuando estan disjuntas debe cumplir complejidad O(1)

    if (lista1.fin->elemento.hora < lista2.inicio->elemento.hora) {

        lista1.fin->siguiente = lista2.inicio;
        lista1.fin = lista2.fin;

    }else {
        if (lista2.fin->elemento.hora < lista1.inicio->elemento.hora) {

            lista2.fin->siguiente = lista1.inicio;

            lista1.inicio = lista2.inicio;
            
        }else {

            uniendoNodos(lista1,lista2);
        }
    }
}

int main() {

    Lista listaLunes, listaMartes, listaMiercoles, listaJueves,listaViernes;

    construir(listaLunes);
    construir(listaMartes);
    construir(listaMiercoles);
    construir(listaJueves);
    construir(listaViernes);

    //Lunes
    insertarAlFinal(listaLunes,{8,6,"Lunes"});
    insertarAlFinal(listaLunes,{10,14,"Lunes"});
    insertarAlFinal(listaLunes,{12,1,"Lunes"});

    //Martes
    insertarAlFinal(listaMartes,{9,3,"Martes"});
    insertarAlFinal(listaMartes,{11,8,"Martes"});

    //Miercoles
    insertarAlFinal(listaMiercoles,{8,2,"Miercoles"});
    insertarAlFinal(listaMiercoles,{9,5,"Miercoles"});
    insertarAlFinal(listaMiercoles,{10,10,"Miercoles"});

    //Jueves
    insertarAlFinal(listaJueves,{14,13,"Jueves"});
    insertarAlFinal(listaJueves,{15,9,"Jueves"});
    insertarAlFinal(listaJueves,{16,11,"Jueves"});

    //Viernes
    insertarAlFinal(listaViernes,{17,4,"Viernes"});
    insertarAlFinal(listaViernes,{18,12,"Viernes"});
    insertarAlFinal(listaViernes,{19,7,"Viernes"});

    imprimir(listaLunes);
    imprimir(listaMartes);
    imprimir(listaMiercoles);
    imprimir(listaJueves);
    imprimir(listaViernes);

    //Para fusionar listas trabajaremos solo con 2 listas, de las cuales 1 de ellas tendran toda la lista fusionada
    fusionarListas(listaLunes,listaMartes);
    fusionarListas(listaLunes,listaMiercoles);
    fusionarListas(listaLunes,listaJueves);
    fusionarListas(listaLunes,listaViernes);

    cout<<endl;

    imprimir(listaLunes);


    return 0;
}
