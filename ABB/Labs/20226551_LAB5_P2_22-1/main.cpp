#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"

NodoArbolBinarioBusqueda* despacharRecursivo(NodoArbolBinarioBusqueda*nodo,int cantidadDespacho) {

    if (cantidadDespacho == 0) return nodo;

    if (nodo == nullptr) {

        cout << "Cantidad que no se logro despachar: "<<cantidadDespacho<<endl;
        return nullptr;
    }

    NodoArbolBinarioBusqueda * minimo = minimoArbol(nodo);

    if (minimo->elemento.cantidad - cantidadDespacho > 0) { //ES DESPACHABLE?

        minimo->elemento.cantidad -= cantidadDespacho;
        return nodo; // AL FINAL LO QUE DEVOLVEMOS ES EL NODO DE LA RAIZ

    }else { // NO DEL TODO ES DESPACHABLE

        int faltante = cantidadDespacho - minimo->elemento.cantidad;

        ElementoArbolBinarioBusqueda aux = minimo->elemento; // copia del dato antes de borrar el nodo
        nodo = eliminarRecursivo(nodo,aux); //ELIMINO EL NODO QUE ES INSUFICIENTE

        return despacharRecursivo(nodo,faltante); //DESPACHO LO QUE FALTA
    }
}

void despachar(ArbolBinarioBusqueda &arbol, int cantidadDespacho) {

    arbol.raiz = despacharRecursivo(arbol.raiz, cantidadDespacho);

}

int main() {

    ArbolBinarioBusqueda arbolitoBB;

    construir(arbolitoBB);

    ElementoArbolBinarioBusqueda elementoArbol[] {
        {20220815,40},
        {20220710,50},
        {20220720,50},
        {20220630,50},
        {20220624,40},
        {20220615,40},
        {20220618,40},
        {20220930,30}
    };

    int n = sizeof(elementoArbol)/sizeof(elementoArbol[0]);

    for (int i=0;i<n;i++) {

        insertar(arbolitoBB,elementoArbol[i]);

    }

    cout << "La representacion, en preorden,del arbol de lotes de productos es: ";
    recorrerPreOrden(arbolitoBB);
    cout <<endl;

    int cantidadSolicitudes;

    cout << "Ingrese la cantidad de solicitudes de despacho:";
    cin >> cantidadSolicitudes;

    for (int i=0;i<cantidadSolicitudes;i++) {

        int cantidadProductosSolicitados;
        cout << "Ingrese la cantidad de unidades para el despacho "<<i+1<<":";
        cin >> cantidadProductosSolicitados;

        despachar(arbolitoBB,cantidadProductosSolicitados);

        cout << "La representacion, en preorden, del arbol de lotes de productos luego del despacho "<<i+1<<" es:"<<endl;
        recorrerPreOrden(arbolitoBB);
        cout<<endl;
    }




    return 0;
}
