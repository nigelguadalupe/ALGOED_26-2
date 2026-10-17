//
// Created by NIGEL on 14/10/2026.
//

#include "iostream"

using namespace std;

#include "funcionesAuxiliares.h"
#include "..\BibliotecaCola\Cola.h"
#include "..\BibliotecaCola\funcionesCola.h"



void generarBinario(int n) {

    Cola colaAuxiliar;
    construir(colaAuxiliar);


    int contador = 0;
    bool primero = true;

    encolar(colaAuxiliar,{1});

    while (contador < n) {

        if (not esColaVacia(colaAuxiliar)) {
            if (not primero) {
                cout << ",";
            }

            ElementoCola elementoAux = desencolar(colaAuxiliar);
            cout <<elementoAux.bit;
            primero = false;
            encolar(colaAuxiliar,{elementoAux.bit*10});
            encolar(colaAuxiliar,{elementoAux.bit*10 +1});
        }
        contador++;
    }
}