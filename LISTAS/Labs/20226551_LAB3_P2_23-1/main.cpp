#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"


void uniendoNodos(Lista&lista1,Lista&lista2) {

    NodoLista * ptrInicio = nullptr;
    NodoLista * ptrFin = nullptr;

    while (not esListaVacia(lista1) and not esListaVacia(lista2)) {

        if (lista1.inicio->elemento.valorImpacto >= lista2.inicio->elemento.valorImpacto) {

            if (ptrInicio == nullptr) {
                ptrInicio = lista1.inicio;
                ptrFin = lista1.inicio;
            }else {
                ptrFin->siguiente = lista1.inicio;
                ptrFin = lista1.inicio;
            }
            lista1.inicio = lista1.inicio->siguiente;
        }else {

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

    //Verificamos cuando una de las listas se haya terminado

    while (not esListaVacia(lista1)) {
        ptrFin->siguiente = lista1.inicio;
        ptrFin = lista1.inicio;
        lista1.inicio = lista1.inicio->siguiente;
    }
    while (not esListaVacia(lista2)) {
        ptrFin->siguiente = lista2.inicio;
        ptrFin = lista2.inicio;
        lista2.inicio = lista2.inicio->siguiente;
    }
    //Actualizamos los punteros finalmente
    lista1.inicio = ptrInicio;
    lista1.fin = ptrFin;
}

void fusionar(Lista&lista1,Lista&lista2) {

    //Primero comprobamos si estan disjuntas o no

    if (lista1.fin->elemento.valorImpacto > lista2.inicio->elemento.valorImpacto) {

        //Actualizamos la lista 1

        lista1.fin->siguiente = lista2.inicio;
        //actualizamos el fin
        lista1.fin = lista2.fin;
    }else {
        if (lista2.fin->elemento.valorImpacto > lista1.inicio->elemento.valorImpacto) {

            lista2.fin->siguiente = lista1.inicio;
            //aqui solo actualizamos el inicio de la lista 1
            lista1.inicio = lista2.inicio;
        }else {
            //CASO EN EL QUE NO SEAN DISJUNTOS

            uniendoNodos(lista1,lista2);
        }
    }
}

int main() {

    Lista accesosNoAutorizados, malware, filtracionDeDatos, denegacionDeServicios, incumplimientoPoliticasSeguridad;


    construir(accesosNoAutorizados);
    construir(malware);
    construir(filtracionDeDatos);
    construir(denegacionDeServicios);
    construir(incumplimientoPoliticasSeguridad);

    insertarAlFinal(accesosNoAutorizados,{'A',15});
    insertarAlFinal(accesosNoAutorizados,{'A',13});
    insertarAlFinal(accesosNoAutorizados,{'A',12});
    insertarAlFinal(accesosNoAutorizados,{'A',11});

    insertarAlFinal(malware,{'B',20});
    insertarAlFinal(malware,{'B',19});

    insertarAlFinal(filtracionDeDatos,{'C',18});
    insertarAlFinal(filtracionDeDatos,{'C',17});
    insertarAlFinal(filtracionDeDatos,{'C',16});

    insertarAlFinal(denegacionDeServicios,{'D',17});
    insertarAlFinal(denegacionDeServicios,{'D',15});
    insertarAlFinal(denegacionDeServicios,{'D',14});
    insertarAlFinal(denegacionDeServicios,{'D',13});
    insertarAlFinal(denegacionDeServicios,{'D',12});

    insertarAlFinal(incumplimientoPoliticasSeguridad,{'E',14});
    insertarAlFinal(incumplimientoPoliticasSeguridad,{'E',12});
    insertarAlFinal(incumplimientoPoliticasSeguridad,{'E',10});
    insertarAlFinal(incumplimientoPoliticasSeguridad,{'E',8});

    imprimir(accesosNoAutorizados);
    imprimir(malware);
    imprimir(filtracionDeDatos);
    imprimir(denegacionDeServicios);
    imprimir(incumplimientoPoliticasSeguridad);

    cout<<endl;

    fusionar(accesosNoAutorizados,malware);
    fusionar(accesosNoAutorizados,filtracionDeDatos);
    fusionar(accesosNoAutorizados,denegacionDeServicios);
    fusionar(accesosNoAutorizados,incumplimientoPoliticasSeguridad);

    imprimir(accesosNoAutorizados);

    return 0;
}
