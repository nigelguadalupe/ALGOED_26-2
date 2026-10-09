#include <iostream>

using namespace std;

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

bool verificarSolicitud(int*ordenLlegada,int*ordenSolicitado,int n) {

    Pila pilaAuxiliar;

    construir(pilaAuxiliar);

    ElementoPila valor;
    bool salioDeLaPila;

    int k = 0; // indice para el orden solicitado

    //Recorremos la orden de llegada de contenedores
    for (int i=0;i<n;i++) {

        salioDeLaPila = false;


        while (not salioDeLaPila) {

            if (not esPilaVacia(pilaAuxiliar) and cima(pilaAuxiliar).numero == ordenSolicitado[i]) {

                desapilar(pilaAuxiliar);
                salioDeLaPila = true;

            }else {
                if (k == n )return false;
                valor.numero = ordenLlegada[k];
                apilar(pilaAuxiliar,valor);
                k++;
            }
        }
    }
    return true;
}
int main() {

    int ordenLlegada[]{1,2,3,4,5,6};
    int ordenSolicitado[]{1,4,5,6,3,2};

    int n = sizeof(ordenLlegada) / sizeof(ordenLlegada[0]);

    if (verificarSolicitud(ordenLlegada, ordenSolicitado,n)) {

        cout << "Se puede cumplir con lo solicitado"<<endl;
    }else {
        cout << "No se puede cumplir con lo solicitado"<<endl;
    }

    return 0;
}
