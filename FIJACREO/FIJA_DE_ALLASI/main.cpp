#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"

void eliminarMultiplos(Lista&lista,NodoLista*recorrido,int valor) {

    if (recorrido == nullptr) {
        return;
    }
    NodoLista *auxiliar = recorrido->siguiente;
    if (recorrido->elemento.codigo % valor == 0) {
        cout << recorrido->elemento.codigo << " ";

        eliminaNodo(lista,recorrido->elemento);
    }

    //NUNCA PODEMOS ELIMINAR EL RECORRIDO COMO TAL, SINO UN AUXILIAR QUE GUARDE
    //INFO DEL RECORRIDO
    eliminarMultiplos(lista,auxiliar,valor);
}

void procesa(Lista&lista,NodoLista*recorrido,int n) {
    //CASO BASEEE
    if (recorrido->elemento.codigo * recorrido->elemento.codigo >= n) {
        return;
    }

    cout << "Numero Procesado: "<< recorrido->elemento.codigo << endl;

    cout << "Numeros Tachados para el "<< recorrido->elemento.codigo << ": ";

    eliminarMultiplos(lista,recorrido->siguiente,recorrido->elemento.codigo);
    cout << endl;

    procesa(lista,recorrido->siguiente,n);
}
void generarLista(Lista &lista, int n) {
    for (int i=2;i<=n;i++) {
        ElementoLista elemento;
        elemento.codigo = i;
        insertarAlFinal(lista,elemento);
    }
}
int main() {

    Lista lista;
    construir(lista);

    int n;

    cout << "Ingrese n: ";
    cin >> n;
    generarLista(lista,n);
    imprimir(lista);
    NodoLista *recorrido = lista.inicio;
    procesa(lista,recorrido,n);
    imprimir(lista);
    return 0;
}
