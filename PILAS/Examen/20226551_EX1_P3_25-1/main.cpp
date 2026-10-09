#include <iostream>

using namespace std;

#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/NuevaPila.h"

ElementoPila nuevodesapilar(NuevaPila& pila) {
    //Debemos sacar el valor de las 2 pilas para que esten sincronizadas

    desapilar(pila.pilaAuxiliar);

    return desapilar(pila.pilaPrincipal);
}

ElementoPila nuevocima(NuevaPila&pila) {
    return cima(pila.pilaPrincipal);
}

bool nuevoespilavacia(NuevaPila&pila) {
    return esPilaVacia(pila.pilaPrincipal);
}

void nuevoapilar(NuevaPila&pila,ElementoPila&fecha) {

    apilar(pila.pilaPrincipal,fecha);//Siempre apilamos primero

    //1era FORMA

    //CUANTO APILAMOS LA PILA AUXILIAR ???
    //Cuando la pila este vacía o si la fecha ingresada es menor al valor de la cima de la pila aux
    //if (esPilaVacia(pila.pilaAuxiliar) or fecha.numero <= cima(pila.pilaAuxiliar).numero) {
    //    apilar(pila.pilaAuxiliar,fecha);
    //}else { // Cuando no es menor pues volvemos a apilar la cima, o sea, el valor menor que estaba en la cima anteriormente
    //    apilar(pila.pilaAuxiliar,cima(pila.pilaAuxiliar));
    //}

    //2da FORMA

    if (esPilaVacia(pila.pilaAuxiliar)) {
        //Apilamos en la pila auxiliar
        apilar(pila.pilaAuxiliar,fecha);
    }else {
        //Si tiene elementos dentro entonces validamos que se cumpla la condición del historico
        if (fecha.numero <= cima(pila.pilaAuxiliar).numero) {
            apilar(pila.pilaAuxiliar,fecha); // Si es menor el numero a ingresar entonces formara nuestro nuevo historico
        }else {
            apilar(pila.pilaAuxiliar,cima(pila.pilaAuxiliar)); //si no es así pues volvemos a apilar el mismo valor
        }
    }
}

void construirNuevaPila(NuevaPila &pila) {

    construir(pila.pilaPrincipal);
    construir(pila.pilaAuxiliar); // AQUI SE GUARDARA EL HISTORICO

}

ElementoPila minimo(NuevaPila& pila) {
    return cima(pila.pilaAuxiliar);
}

int main() {

    NuevaPila pila;

    construirNuevaPila(pila);

    //Procedemos a crear el nuevo apilar
    ElementoPila elemento1;
    elemento1.numero = 201809;
    nuevoapilar(pila,elemento1);

    ElementoPila elemento2;
    elemento2.numero = 202010;
    nuevoapilar(pila,elemento2);

    ElementoPila elemento3;
    elemento3.numero = 202109;
    nuevoapilar(pila,elemento3);

    ElementoPila elemento4;
    elemento4.numero = 201510;
    nuevoapilar(pila,elemento4);

    ElementoPila elemento5;
    elemento5.numero = 202409;
    nuevoapilar(pila,elemento5);


    cout << minimo(pila).numero << endl;

    nuevodesapilar(pila);
    nuevodesapilar(pila);

    cout << minimo(pila).numero << endl;

    return 0;
}
