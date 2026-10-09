#include <iostream>

using namespace std;

#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

// Estrategia (pasarPila): en cada vuelta se extrae el dato del FONDO de
// pilaOrigen. Para llegar a el se pasan los demas a pilaDestino contando
// cuantos son (n); luego se devuelven esos n a pilaOrigen y el dato del fondo
// se apila en pilaDestino. Asi los guerreros pasan en el mismo orden, sin
// memoria ni estructuras extra. Complejidad O(n^2).

void pasarPila(Pila&pilaOrigen,Pila&pilaDestino) {

    ElementoPila valor;

    while (not esPilaVacia(pilaOrigen)) {

        valor = desapilar(pilaOrigen);
        int n = 0;

        while (not esPilaVacia(pilaOrigen)) {
            apilar(pilaDestino,valor);
            valor = desapilar(pilaOrigen);
            n++;
        }

        while (n > 0) {
            apilar(pilaOrigen,desapilar(pilaDestino));
            n--;
        }
        apilar(pilaDestino,valor);
    }

}

// Estrategia (ordenarPila): ordenamiento recursivo con una unica pila
// auxiliar recibida por referencia (robotKupa2, que esta vacia tras la
// fusion). En cada llamada se busca el MENOR de los n datos de arriba: los
// demas pasan a la auxiliar, el menor se apila en el fondo y luego se
// devuelve la auxiliar. Se repite con n-1. Asi el mayor queda en el tope.

void ordenarPila(Pila&robotKupa1,Pila&pilaAuxiliar,int n) {
    ElementoPila minimo, valorActual;

    if (n == 0) return;
    minimo = desapilar(robotKupa1);

    for (int i=1;i<n;i++) {
        valorActual = desapilar(robotKupa1);

        //Aqui el ordenamiento es de mayor a menor
        //Sacamos el menor siempre para ponerlo al fondo de la pila
        if (valorActual.numero < minimo.numero) {

            apilar(pilaAuxiliar,minimo);
            minimo = valorActual;

        }else {
            apilar(pilaAuxiliar,valorActual);
        }
    }
    apilar(robotKupa1,minimo);

    while (not esPilaVacia(pilaAuxiliar)) {
        valorActual = desapilar(pilaAuxiliar);
        apilar(robotKupa1,valorActual);
    }

    ordenarPila(robotKupa1,pilaAuxiliar,n-1);
}

// Estrategia (fusionarPila): se pasan todos los datos de robotKupa2 a
// robotKupa1 con desapilar y apilar, reutilizando una de las dos pilas
// existentes. robotKupa2 queda vacia.

void fusionarPila(Pila&robotKupa1,Pila&robotKupa2) {

    while (not esPilaVacia(robotKupa2)) {
        apilar(robotKupa1,desapilar(robotKupa2));
    }

}

int main() {

    Pila robotKupa1, robotKupa2;

    construir(robotKupa1);
    construir(robotKupa2);

    //Robot Kupa 1
    ElementoPila kupa;
    kupa.numero = 27;
    apilar(robotKupa1, kupa);
    kupa.numero = 30;
    apilar(robotKupa1, kupa);
    kupa.numero = 56;
    apilar(robotKupa1, kupa);
    kupa.numero = 15;
    apilar(robotKupa1, kupa);
    kupa.numero = 85;
    apilar(robotKupa1, kupa);
    kupa.numero = 20;
    apilar(robotKupa2, kupa);
    kupa.numero = 68;
    apilar(robotKupa2, kupa);
    kupa.numero = 22;
    apilar(robotKupa2, kupa);
    kupa.numero = 45;
    apilar(robotKupa2, kupa);

    cout << "Robot Kupa1: ";
    imprimir(robotKupa1);

    cout << "Robot Kupa2: ";
    imprimir(robotKupa2);

    fusionarPila(robotKupa1,robotKupa2);
    //Las pilas quedan fucionadas en robotKupa1
    //imprimir(robotKupa1);

    //Usamos robotKupa2 como la pila auxiliar

    ordenarPila(robotKupa1,robotKupa2,robotKupa1.longitud);

    cout<< "Pila unica ordenada: ";
    imprimir(robotKupa1);

    pasarPila(robotKupa1,robotKupa2);

    cout << "Pila en el mundo champinon: ";

    imprimir(robotKupa2);

    return 0;
}
