#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"


void aislarEquipos(Lista&lista,NodoLista*anterior, NodoLista*recorrido,int& equiposComprometidos){

    if (recorrido == nullptr) {
        return; // Si termina de recorrer la lista se termina

    }

    //Si es un equipo comprometido
    if (recorrido->elemento.codigo < 0){
        equiposComprometidos++;
    }

    aislarEquipos(lista,recorrido->siguiente,anterior,equiposComprometidos);
}

int main() {


    Lista listaEquipos;

    construir(listaEquipos);

    insertarAlFinal(listaEquipos,{101});
    insertarAlFinal(listaEquipos,{-102});
    insertarAlFinal(listaEquipos,{103});
    insertarAlFinal(listaEquipos,{-104});
    insertarAlFinal(listaEquipos,{-105});
    insertarAlFinal(listaEquipos,{106});

    int equiposComprometidos = 0;

    cout << "Lista original:"<<endl;
    imprimir(listaEquipos);

    // Necesitaremos un nodoRecorrido,nodoAnterior
    // nodoAnterior es nullptr en un inicio

    aislarEquipos(listaEquipos,nullptr,listaEquipos.inicio,equiposComprometidos);

    cout << "Lista reorganizada:"<<endl;

    imprimir(listaEquipos);

    cout << "Equipos comprometidos: "<<equiposComprometidos<<endl;

    return 0;
}
