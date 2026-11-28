#include <iostream>

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"

using namespace std;

NodoArbolBinarioBusqueda * despacharRecursivo(NodoArbolBinarioBusqueda*nodo,int cantidad) {

    if (cantidad == 0) return nodo;

    if (nodo == nullptr) {

        cout << "Cantidad que no se logro despachar: "<<cantidad<<endl;
        return nullptr;
    }

    NodoArbolBinarioBusqueda *minimo = minimoArbol(nodo);

    //Es despachable ?
    if (minimo->elemento.cantidad - cantidad > 0) {


        minimo->elemento.cantidad -= cantidad;

        return nodo; //Al final lo que devolvemos es el nodo de la raiz

    }else { //NO DEL TODO ES DESPACHABLE

        int faltante = cantidad - minimo->elemento.cantidad;

        //Copia del dato antes de borrar
        ElementoArbolBinarioBusqueda aux = minimo->elemento;

        //Eliminamos el nodo que es insuficiente
        nodo = eliminarRecursivo(nodo,aux);

        return despacharRecursivo(nodo,faltante);

    }

}

//En realidad lo haremos recursivo y luego iterativo

void despachar(ArbolBinarioBusqueda&arbol,int despacho) {

    arbol.raiz = despacharRecursivo(arbol.raiz,despacho);
}

int main() {


    ArbolBinarioBusqueda arbolito;

    construir(arbolito);

    ElementoArbolBinarioBusqueda elementoABB;

    //inciso A

    insertar(arbolito,{20170620,20});
    insertar(arbolito,{20170810,20});
    insertar(arbolito,{20180211,20});
    insertar(arbolito,{20180409,10});

    //inciso B y C

    int despacho;

    cout << "Ingrese cantidad a despachar :";
    cin >> despacho;

    recorrerEnOrden(arbolito);
    cout << endl;

    despachar(arbolito,despacho);

    //inciso D

    recorrerEnOrden(arbolito);

    return 0;
}
