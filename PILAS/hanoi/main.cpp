#include <iostream>

#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/Pila.h"

using namespace std;

// void hanoi(int n,Pila &pilaOrigen,Pila &pilaDestino,Pila &pilaAux)
// {
//     if (n==1)
//     {
//         apilar(pilaDestino,desapilar(pilaOrigen));
//         return;
//     }
//     hanoi(n-1,pilaOrigen,pilaAux,pilaDestino);
//     apilar(pilaDestino,desapilar(pilaOrigen));
//     hanoi(n-1,pilaAux,pilaDestino,pilaOrigen);
// }


void hanoi(int n,Pila&pilaOrigen,Pila&pilaDestino,Pila&pilaAux) {

    if (n == 1) {
        apilar(pilaDestino,desapilar(pilaOrigen));
        return;
    }
    hanoi(n-1,pilaOrigen,pilaAux,pilaDestino);
    apilar(pilaDestino,desapilar(pilaOrigen));
    hanoi(n-1,pilaAux,pilaDestino,pilaOrigen);
}
int main()
{
    int n=4;
    Pila pilaOrigen, pilaDestino, pilaAux;
    construir(pilaOrigen);
    construir(pilaDestino);
    construir(pilaAux);
    ElementoPila elemento;
    for (int i = 4; i > 0; i--)
    {
        elemento.numero = i;
        //cout << i<<endl;
        apilar(pilaOrigen, elemento);
    }
    cout << "Pila Origen: ";
    imprimir(pilaOrigen);
    cout << "Pila Aux: ";
    imprimir(pilaAux);
    cout << "Pila Destino: ";
    imprimir(pilaDestino);
    //hanoi(n,pilaOrigen,pilaDestino,pilaAux);

    hanoi(n,pilaOrigen,pilaDestino,pilaAux);

    cout << "Pila Origen: ";
    imprimir(pilaOrigen);
    cout << "Pila Aux: ";
    imprimir(pilaAux);
    cout << "Pila Destino: ";
    imprimir(pilaDestino);



    return 0;
}
