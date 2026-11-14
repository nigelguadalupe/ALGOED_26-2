//
// Created by NIGEL on 19/10/2026.
//

#include <iostream>
#include <ostream>

using namespace std;

#include "FuncionesAuxiliares.h"

int encontrarMenor(int*arreglo,int inicio,int fin) {

    if ( inicio == fin) return arreglo[inicio];

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] < arreglo[fin]) {
        return encontrarMenor(arreglo,inicio,centro);
    }else {
        return encontrarMenor(arreglo,centro+1,fin);
    }
}

void merge(int*arreglo,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int P[longitud1+1];
    int Q[longitud2+1];

    P[longitud1]=INT_MAX;
    Q[longitud2]=INT_MAX;

    for (int i = inicio;i<=centro;i++) {
        P[i - inicio]=arreglo[i];
    }
    for (int i = centro + 1;i<=fin;i++) {
        Q[i-(centro+1)]=arreglo[i];
    }

    int p = 0,q = 0;
    for (int i=inicio;i<=fin;i++) {
        if (P[p]<Q[q]) {
            arreglo[i] = P[p++];
        }else {
            arreglo[i] = Q[q++];
        }
    }
}

void mergeSort(int*arreglo,int inicio,int fin) {

    if (inicio == fin) return;
    int centro = (inicio + fin) / 2;

    mergeSort(arreglo,inicio,centro);
    mergeSort(arreglo,centro+1,fin);
    merge(arreglo,inicio,centro,fin);
}


void buscaSolo(int*arreglo,int inicio,int fin) {

    if (inicio > fin) {
        return;
    }

    if (inicio == fin) {
        cout << "Busca solo: "<<arreglo[inicio]<<endl;
        return;
    }

    int medio = (inicio + fin) / 2;

    //Si ese no es el caso pues analizamos si el medio es par o impar
    if (medio %2 == 0) {
        if (arreglo[medio] == arreglo[medio + 1]) {
            buscaSolo(arreglo,medio+2,fin);
        }else {
            buscaSolo(arreglo,inicio,medio);
        }
    }else {
        if (arreglo[medio] == arreglo[medio-1]) {
            buscaSolo(arreglo,medio+1,fin);
        }else {
            buscaSolo(arreglo,inicio,medio);
        }
    }

}

// {1,1,1,0,0,0,0};
int cuentaCero(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin)/2;

    if (arreglo[centro] == 0) {
        return cuentaCero(arreglo,inicio,centro-1,cantidad+fin-centro+1);
    }else {
        return cuentaCero(arreglo,centro+1,fin,cantidad);
    }

}
int cuentaCeros(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] == 0) {
        return cuentaCeros(arreglo, centro+1, fin, cantidad+centro-inicio+1);
    }else {
        return cuentaCeros(arreglo, inicio, centro-1, cantidad);
    }
}


void imprimir(int*arreglo2,int n2) {

    for (int i=0;i<n2;i++) {
        cout << arreglo2[i] << " ";
    }
    cout << endl;
}


int encontrarSumaMaxima(int*arreglo,int inicio,int fin) {

    if ( inicio == fin) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin) / 2;

    int izquierda = encontrarSumaMaxima(arreglo,inicio,centro);
    int derecha = encontrarSumaMaxima(arreglo,centro+1,fin);
    int sumaCentro = sumaCentroMaxima(arreglo,inicio,centro,fin);

    return max(max(izquierda,derecha),sumaCentro);

}


int sumaCentroMaxima(int*arreglo,int inicio,int centro,int fin) {

    int suma = 0;
    int sumaIzquierda = INT_MIN;
    int sumaDerecha = INT_MIN;

    for (int i=centro;i>=inicio;i--) {
        suma += arreglo[i];
        if (suma > sumaIzquierda) {
            sumaIzquierda = suma;
        }
    }

    suma = 0;

    for (int i = centro+1;i<=fin;i++) {
        suma += arreglo[i];
        if (suma > sumaDerecha) {
            sumaDerecha = suma;
        }
    }

    return sumaIzquierda + sumaDerecha;
}

int encontrarMontania(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return arreglo[inicio];
    }
    int centro = (inicio + fin) / 2;

    if (arreglo[centro] > arreglo[centro + 1]) {
        return encontrarMontania(arreglo,inicio,centro);
    }else {
        return encontrarMontania(arreglo,centro+1,fin);
    }
}

int mergeInversiones(int *arr, int inicio, int centro, int fin) {

    int size = fin-inicio+1;
    int temp[size];

    for (int i=0; i<size; i++) temp[i] = arr[inicio+i];

    int izq = 0;
    int der = centro-inicio+1;
    int inversiones = 0;

    for (int i=0; i<size; i++) {

        if (der <= fin-inicio) {

            if (izq<=centro-inicio) {

                if (temp[izq]>temp[der]){
                    //inversiones += (centro-inicio-izq+1);
                    inversiones += (centro-inicio+1) - izq;
                    arr[inicio+i] = temp[der++];
                }
                else arr[inicio+i] = temp[izq++];

            }
            else arr[i+inicio] = temp[der++];
        }
        else arr[i+inicio] = temp[izq++];
    }

    return inversiones;
}

int numeroInversiones(int *arr, int inicio, int fin) {

    if (inicio>=fin) return 0;

    int centro = (fin+inicio)/2;

    int izq = numeroInversiones(arr, inicio, centro);
    int der = numeroInversiones(arr, centro+1, fin);
    int medio = mergeInversiones(arr, inicio, centro, fin);

    return izq+der+medio;
}

// Estrategia: busqueda binaria; si arreglo[centro] == arreglo[0] + centro todavia no llegue al duo (voy a la derecha),
// sino el duo esta en el centro o antes (voy a la izquierda incluyendo el centro).

int buscaDuo(int *arreglo, int inicio, int fin) {

    if (inicio == fin) return arreglo[inicio];
    int centro = (inicio + fin) / 2;
    if (arreglo[centro] - arreglo[0] == centro) {
        return buscaDuo(arreglo, centro + 1, fin);
    }else {
        return buscaDuo(arreglo, inicio, centro);
    }

}