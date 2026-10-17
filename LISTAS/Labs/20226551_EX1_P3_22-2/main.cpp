#include <iostream>
#include <cmath>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"

//El enunciado indica : Se busca un numero que no haya sido tachado
//                      y si el numero es primo se procede a tachar (eliminar)
//                      todos sus múltiplos y así sucesivamente se repite
void eliminarMultiplos(Lista&lista,NodoLista*recorrido,int valorActual) {

    if (recorrido == nullptr) {
        return; // Si termina de recorrer
    }

    NodoLista *auxiliar = recorrido->siguiente;

    //Si el numero a evaluar es primo
    if (recorrido->elemento.codigo%1 == 0 and recorrido->elemento.codigo % valorActual == 0) {

        cout << recorrido->elemento.codigo << " ";

        eliminaNodo(lista,recorrido->elemento);
    }

    //Nunca podemos eliminar tal cual el recorrido, sino un auxiliar que tambien guarde
    // el recorrido
    eliminarMultiplos(lista,auxiliar,valorActual);
}

void proceso(Lista&listaCriba,NodoLista*recorrido,int n) {

    //El proceso termina cuando el cuadrado del mayor número confirmado como primo
    //(numero a procesar) es mayor que n.

    if (recorrido == nullptr or recorrido->elemento.codigo*recorrido->elemento.codigo>n) {
        return;
    }

    cout<<"Numero Procesado: "<<recorrido->elemento.codigo<<endl;

    cout <<"Numeros Tachados para el "<<recorrido->elemento.codigo<<":";

    //Segun el enunciado si el valor actual que se encuentra es primo
    //Se eliminara el siguiente
    eliminarMultiplos(listaCriba,recorrido->siguiente,recorrido->elemento.codigo);
    cout<<endl;

    proceso(listaCriba,recorrido->siguiente,n);

}


void generarLista(Lista&listaCriba,int n) {

    ElementoLista elemento;
    for (int i=2;i<=n;i++) {
        elemento.codigo = i;
        insertarAlFinal(listaCriba,elemento);
    }

}

int main() {

    int n;

    cout << "Ingresa n: ";
    cin >> n;

    Lista listaCriba;

    construir(listaCriba);

    generarLista(listaCriba,n);

    imprimir(listaCriba);

    //FUNCION RECURSIVA

    NodoLista *recorrido = listaCriba.inicio;

    proceso(listaCriba,recorrido,n);

    return 0;
}
