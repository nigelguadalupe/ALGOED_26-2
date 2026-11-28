#include <iostream>

using namespace std;

#define TURNOS 4
#define DIAS 7
#define TOTAL 28

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"

int comparaElementos3(ElementoArbolBinarioBusqueda&a,ElementoArbolBinarioBusqueda&b) {

    if (a.cantidadProducida == b.cantidadProducida) {

        return comparaElementos2(a,b);

    }else if (a.cantidadProducida > b.cantidadProducida) {

        return 1;

    }else{

        return -1;

    }
}

void insertarCantidadRecursivo(NodoArbolBinarioBusqueda*&raiz,ElementoArbolBinarioBusqueda&elemento) {

    if (esNodoVacio(raiz)) {
        plantarNodoArbolBinario(raiz,nullptr,elemento,nullptr);
    }else {
        //COMPARAMOS POR CANTIDAD
        if (comparaElementos3(raiz->elemento,elemento)>0) {

            insertarCantidadRecursivo(raiz->izquierda,elemento);

        }else if (comparaElementos3(raiz->elemento,elemento)<0){

            insertarCantidadRecursivo(raiz->derecha,elemento);

        }
    }
}

void insertarCantidad(ArbolBinarioBusqueda&arbol,ElementoArbolBinarioBusqueda&elemento) {

    insertarCantidadRecursivo(arbol.raiz,elemento);
}

void merge(ElementoArbolBinarioBusqueda*auxiliar,int inicio,int centro,int fin) {
    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    ElementoArbolBinarioBusqueda A[longitud1 + 1];
    ElementoArbolBinarioBusqueda B[longitud2 + 1];

    A[longitud1].cantidadProducida = INT_MAX;
    B[longitud2].cantidadProducida = INT_MAX;

    for (int i=inicio;i<=centro;i++) {

        A[i-inicio] = auxiliar[i];

    }

    for (int i=centro+1;i<=fin;i++) {

        B[i-(centro+1)] = auxiliar[i];

    }

    //contadores
    int p = 0, q = 0;

    for (int i=inicio;i<=fin;i++) {

        if (A[p].cantidadProducida<=B[q].cantidadProducida) {
            auxiliar[i] = A[p++];
        }else {
            auxiliar[i] = B[q++];
        }

    }

}

void mergeSort(ElementoArbolBinarioBusqueda*auxiliar,int inicio,int fin) {

    //No olvidar, caso base evalua cuando solo hay 1 elemento
    if (inicio == fin) {
        return;
    }

    int centro = (inicio + fin)/2;

    mergeSort(auxiliar,inicio,centro);
    mergeSort(auxiliar,centro+1,fin);
    merge(auxiliar,inicio,centro,fin);

}


void insertarPuntoMedio(ArbolBinarioBusqueda& arbol ,ElementoArbolBinarioBusqueda*auxiliar,int inicio,int fin
    ,bool esPorCantidad) {

    if (inicio > fin) return;

    int medio = (inicio + fin) / 2;

    //Evaluamos si sera una insersion por dia - turno o por cantidad

    if (esPorCantidad) {
        insertarCantidad(arbol,auxiliar[medio]);
    }else {
        insertar(arbol,auxiliar[medio]);
    }

    insertarPuntoMedio(arbol,auxiliar,inicio,medio-1,esPorCantidad);

    insertarPuntoMedio(arbol,auxiliar,medio+1,fin,esPorCantidad);

}

//Recorro la matriz por dia y luego por turno y la paso a un arreglo auxiliar

void llenarAuxiliar(int matriz[TURNOS][DIAS], ElementoArbolBinarioBusqueda*auxiliar) {

    int k = 0;

    for (int dia = 0;dia<DIAS;dia++) {

        for (int turno = 0; turno < TURNOS; turno++) {

            auxiliar[k].dia = dia + 1;
            auxiliar[k].turno = turno + 1;
            auxiliar[k].cantidadProducida = matriz[turno][dia];

            k++;

        }

    }

}

void insertacantidad(ArbolBinarioBusqueda&arbol,int matriz[TURNOS][DIAS]) {

    ElementoArbolBinarioBusqueda auxiliar[TOTAL];

    llenarAuxiliar(matriz, auxiliar);

    //ANTES DE REALIZAR EL PUNTO MEDIO DEBEMOS ORDENAR ARREGLO QUE GUARDA LOS ELEMENTOS DEL ARBOL

    //realizaremos un merge sort

    mergeSort(auxiliar,0,TOTAL-1);

    insertarPuntoMedio(arbol,auxiliar,0,TOTAL - 1 , true);
}

void imprimirReporte(ArbolBinarioBusqueda&arbolBBA) {

    cout<<"RECORRIDO EN ORDEN:"<<endl;

    recorrerEnOrden(arbolBBA);

    cout<<endl;
    cout<<endl;

    if (esEquilibrado(arbolBBA)) {
        cout << "Es equilibrado " << endl;
    }else {
        cout << "No es equilibrado " << endl;
    }

}

//La matriz recorrida por dia y turno ya esta ordenada por (dia, turno)
//La paso al auxiliar y la inserto por el punto medio

void insertardiaturno(ArbolBinarioBusqueda&arbol,int matriz[TURNOS][DIAS]) {

    ElementoArbolBinarioBusqueda auxiliar[TOTAL];

    llenarAuxiliar(matriz, auxiliar);

    insertarPuntoMedio(arbol,auxiliar,0,TOTAL - 1 , false);
}

int main() {

    ArbolBinarioBusqueda arbolBBA;

    construir(arbolBBA);

    int matriz[TURNOS][DIAS] {

        {100,103,100,101,100,99,100},
        {100,102,102,92,99,100,98},
        {100,100,102,100,100,101,100},
        {98,96,93,99,100,102,95}

    };
    //Parte a)

    //InsertaDiaTurno -> Generar un arbol equilibrado

    insertardiaturno(arbolBBA,matriz);

    imprimirReporte(arbolBBA);

    //Parte b)
    ArbolBinarioBusqueda arbolBBB;

    construir(arbolBBB);

    //InsertaCantidad

    insertacantidad(arbolBBB,matriz);

    imprimirReporte(arbolBBB);

    return 0;
}
