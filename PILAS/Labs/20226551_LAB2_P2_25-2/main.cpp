#include <iostream>

using namespace std;

#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

void ordenarPila(Pila&pilaDestino,Pila&pilaAuxiliar,int n) {

    ElementoPila maximo, valorActual;

    if (n == 0) return;
    maximo = desapilar(pilaDestino);

    for (int i=1;i<n;i++) {
        valorActual = desapilar(pilaDestino);
        if (valorActual.numero > maximo.numero) {
            apilar(pilaAuxiliar,maximo);
            //actualizamos maximo
            maximo = valorActual;
        }else {
            apilar(pilaAuxiliar,valorActual);
        }
    }
    apilar(pilaDestino,maximo);

    while (not esPilaVacia(pilaAuxiliar)) {
        apilar(pilaDestino,desapilar(pilaAuxiliar));
    }

    ordenarPila(pilaDestino,pilaAuxiliar,n-1);
}

void fusionarPilas(Pila&pilaA,Pila&pilaB,Pila&pilaC) {


    //Primero apilamos todo en B
    while (not esPilaVacia(pilaA)) {
        apilar(pilaC,desapilar(pilaA));
    }

    while (not esPilaVacia(pilaB)) {
        apilar(pilaC,desapilar(pilaB));
    }

    Pila pilaAuxiliar;
    construir(pilaAuxiliar);
    ordenarPila(pilaC,pilaAuxiliar,pilaC.longitud);
}


// Estrategia: se pasan todos los paquetes de A y B a C. Luego se ordena C
// recursivamente con una unica pila auxiliar: en cada llamada se busca el mas
// pesado de los n de arriba, se deja en el fondo y se repite con n-1.


int main() {

    Pila pilaA,pilaB,pilaC;

    construir(pilaA);
    construir(pilaB);
    construir(pilaC);

    ElementoPila elemento;
    elemento.numero = 20;
    apilar(pilaA,elemento);
    elemento.numero = 15;
    apilar(pilaA,elemento);
    elemento.numero = 5;
    apilar(pilaA,elemento);

    elemento.numero = 18;
    apilar(pilaB,elemento);
    elemento.numero = 12;
    apilar(pilaB,elemento);
    elemento.numero = 10;
    apilar(pilaB,elemento);
    elemento.numero = 2;
    apilar(pilaB,elemento);

    imprimir(pilaA);

    imprimir(pilaB);

    //Todo estara en la pilaC

    fusionarPilas(pilaA,pilaB,pilaC);

    imprimir(pilaC);

    return 0;
}
