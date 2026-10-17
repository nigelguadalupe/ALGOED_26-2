#include <iostream>
#include <fstream>

using namespace std;

#define CANT_TICKETS 7

#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaCola/ElementoCola.h"
#include "BibliotecaCola/Cola.h"

bool validarPrioridad(ElementoCola &valorActual, ElementoCola &criterio) {

    if (valorActual.gravedad < criterio.gravedad) return true;
    if (valorActual.gravedad > criterio.gravedad) return false;

    // misma gravedad: decide la edad
    if (valorActual.edad > criterio.edad) return true;
    if (valorActual.edad < criterio.edad) return false;

    // misma edad y misma gravedad: decide la hora de llegada
    if (valorActual.horaLlegada > criterio.horaLlegada) return true;
    if (valorActual.horaLlegada < criterio.horaLlegada) return false;

    return false;
}

void ordenarColaRecursivo(Cola&colaHospital,int cantidadElementos) {

    ElementoCola valorActual,criterio;

    if (cantidadElementos == 0 ) return;

    criterio = desencolar(colaHospital);

    for (int i = 1;i<cantidadElementos;i++ ) {
        valorActual = desencolar(colaHospital);

        if (validarPrioridad(valorActual,criterio)) {

            encolar(colaHospital,criterio);
            criterio = valorActual;
        }else {
            encolar(colaHospital,valorActual);
        }
    }

    ordenarColaRecursivo(colaHospital,cantidadElementos-1);
    encolar(colaHospital,criterio);
}


void leerCola(Cola&colaHospital,ElementoCola&elemento) {

    ifstream arch("tickets.txt",ios::in);

    if (not arch.is_open()) {
        cout<<" El archivo no se pudo abrir pues papoi"<<endl;
        exit(1);
    }

    while (true) {
        arch >> elemento.ticket;
        if (arch.eof())break;
        arch >> elemento.gravedad >> elemento.edad >> elemento.horaLlegada;

        encolar(colaHospital,elemento);
    }
}

//Como no podremos usar un puntero en la Cola.h ni en el NodoCola.h tendremos que
//Insertar y luego ordenar la cola segun la prioridad que pide
void encolarConPrioridad(ElementoCola&elemento,Cola&colaHospital){

    //1ero : Insertamos con un txt
    leerCola(colaHospital,elemento);

    //2do : Ordenamos segun prioridad
    ordenarColaRecursivo(colaHospital,colaHospital.longitud);
}

int main() {

    //ENCOLAR CON PRIORIDAD SIN MODIFICAR NodoCola.h ni Cola.h

    Cola colaHospital;
    ElementoCola elemento;
    construir(colaHospital);

    encolarConPrioridad(elemento,colaHospital);

    imprimir(colaHospital);

    return 0;
}
