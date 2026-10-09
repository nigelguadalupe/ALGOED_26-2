#include <iostream>

using namespace std;

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"


//UN ORDENA PILA RECURSIVO

void ordenaPila(Pila&pilaPrincipal,int cantidadElementos) {

    ElementoPila maximo, valorActual;

    Pila pilaAuxiliar;

    //CASO BASE

    if (cantidadElementos == 0) return;

    construir(pilaAuxiliar);

    maximo = desapilar(pilaPrincipal);

    for (int i=1;i<cantidadElementos;i++) {

        valorActual = desapilar(pilaPrincipal);

        //CONSULTAMOS SI ES QUE EL VALOR ACTUAL ES EL MAXIMO PUES ESTE SE INSERTARA EN EL ORDEN

        // Lo que se busca es insertar el numero que no sea el maximo en la pila Auxiliar y así
        //tener el maximo para apilarlo en la pila principal y así susesivamente

        if (valorActual.numero > maximo.numero) {

            apilar(pilaAuxiliar,maximo);
            maximo = valorActual;

        }else {

            apilar(pilaAuxiliar,valorActual);

        }
    }

    apilar(pilaPrincipal,maximo);

    while (not esPilaVacia(pilaAuxiliar)) {

        valorActual = desapilar(pilaAuxiliar);
        apilar(pilaPrincipal,valorActual);
    }

    //PROCEDEMOS CON LA RECURSIVIDAD
    ordenaPila(pilaPrincipal,cantidadElementos-1);
}

void pasaPila(Pila&pilaOrigen,Pila&pilaDestino) {

    while (not esPilaVacia(pilaOrigen)) {

        ElementoPila elemento = desapilar(pilaOrigen);

        int n = 0; // Contador

        while (not esPilaVacia(pilaOrigen)) {

            apilar(pilaDestino,elemento);
            elemento = desapilar(pilaOrigen);

            n++;
        }

        //Devolvemos los valores a la pila principal
        while (not esPilaVacia(pilaDestino) and n > 0) {
            apilar(pilaOrigen,desapilar(pilaDestino));
            //Vamos disminuyendo la cantidad
            n--;
        }
        //Finalmente apilamos el valor que este mas al fondo o sea el primr valor que se apilo
        // Que en realidad es el valor que le sigue para que el orden este tal cual
        apilar(pilaDestino,elemento);

    }
}

int main() {

    Pila pilaPrincipal, pilaAuxiliar;

    construir(pilaPrincipal);
    construir(pilaAuxiliar);


    ElementoPila elemento;
    elemento.numero = 20;
    apilar(pilaPrincipal, elemento);
    elemento.numero = 10;
    apilar(pilaPrincipal, elemento);
    elemento.numero = 30;
    apilar(pilaPrincipal,elemento);
    elemento.numero = 50;
    apilar(pilaPrincipal,elemento);
    elemento.numero = 5;
    apilar(pilaPrincipal,elemento);

    cout << "Pila Principal: ";

    imprimir(pilaPrincipal);

    cout << "Pila Auxiliar: ";

    imprimir(pilaAuxiliar);

    pasaPila(pilaPrincipal,pilaAuxiliar);

    cout << "Pila Principal: ";

    imprimir(pilaPrincipal);

    cout << "Pila Auxiliar: ";

    imprimir(pilaAuxiliar);

    cout << "Ordenar la pila"<<endl;

    ordenaPila(pilaAuxiliar,5);

    imprimir(pilaAuxiliar);

    return 0;
}
