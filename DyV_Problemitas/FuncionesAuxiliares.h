//
// Created by NIGEL on 19/10/2026.
//

#ifndef DYV_PROBLEMITAS_FUNCIONESAUXILIARES_H
#define DYV_PROBLEMITAS_FUNCIONESAUXILIARES_H

void buscaSolo(int*arreglo,int inicio,int fin);
void mergeSort(int*arreglo,int inicio,int fin);
int cuentaCero(int*arreglo,int inicio,int fin,int cantidad);
int cuentaCeros(int*arreglo,int inicio,int fin,int cantidad);
void imprimir(int*arreglo2,int n2);
int encontrarMenor(int*arreglo,int inicio,int fin);
int encontrarSumaMaxima(int*arreglo,int inicio,int fin);
int sumaCentroMaxima(int*arreglo,int inicio,int centro,int fin);
int encontrarMontania(int*arreglo,int inicio,int fin);
int numeroInversiones(int *arr, int inicio, int fin);
int mergeInversiones(int *arr, int inicio, int centro, int fin);
int buscaDuo(int*arreglo,int inicio,int fin);

#endif //DYV_PROBLEMITAS_FUNCIONESAUXILIARES_H
