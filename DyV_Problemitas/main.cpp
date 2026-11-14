#include <iostream>

using namespace std;

#include "FuncionesAuxiliares.h"

int main() {


    //1ero

    int arreglo[]{1,1,3,3,4,5,5,7,7,8,8};
    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    buscaSolo(arreglo,0,n-1);

    //2do

    int arreglo2[]{1,1,1,0,0,0,0};
    int n2 = sizeof(arreglo2)/sizeof(arreglo2[0]);

    cout << "Sin MergeSort:"<<endl;
    cout << cuentaCero(arreglo2,0,n2-1,0)<<endl;
    cout << "Con MergeSort:"<<endl;
    //Como no indica complejidad podría hacer un merge sort
    mergeSort(arreglo2,0,n2-1);
    cout << "La cantidad de Ceros es :" << cuentaCeros(arreglo2,0,n2-1,0) << endl;
    imprimir(arreglo2,n2);


    //3ero

    int arreglo3[]{5,6,1,2,3,4};
    int n3 = sizeof(arreglo3)/sizeof(arreglo3[0]);

    cout << "El elemento mínimo del arreglo es: "<<encontrarMenor(arreglo3,0,n3-1)<<endl;

    //4to

    int arreglo4[]{-2,-5,6,-2,-3,1,5,-6};
    int n4 = sizeof(arreglo4)/sizeof(arreglo4[0]);

    cout << "La suma maxima es: "<<encontrarSumaMaxima(arreglo4,0,n4-1)<<endl;

    //5to

    int arreglo5[]{8,10,20,80,100,200,400,500,3,2,1};
    int n5 = sizeof(arreglo5)/sizeof(arreglo5[0]);

    cout << "El maximo valor en el arreglo es: "<<encontrarMontania(arreglo5,0,n5-1)<<endl;

    //6to

    //Dado un arreglo de enteros, encontrar el número de inversiones.
    //Una inversión es un par de elementos A[i] y A[j] tal que i < j y
    //A[i] > A[j].


    int arreglo_1[] = {1, 2, 3, 4, 5}; //no hay inversiones
    int arreglo_2[] = {5, 4, 3, 2, 1}; // todas las parejas son inversiones
    int arreglo_3[] = {2, 4, 1, 3, 5}; // tenemos 3 inversiones (2,1),(4,1),(4,3); donde i<j y A[i] > A[j]
    int n6 = sizeof (arreglo_1) / sizeof (arreglo_1[0]);

    imprimir(arreglo_3,n6);
    cout << "Inversiones 1: " << numeroInversiones(arreglo_1, 0, n6 - 1) << endl;
    cout << "Inversiones 2: " << numeroInversiones(arreglo_2, 0, n6 - 1) << endl;
    cout << "Inversiones 3: " << numeroInversiones(arreglo_3, 0, n6 - 1) << endl;

    imprimir(arreglo_3,n6);


    //7mo PLUS
    int arreglo7[]{1,1,2,3,4,5,6,7,8};
    int n7 = sizeof(arreglo7)/sizeof(arreglo7[0]);

    cout << "El elemento solo duplicado es: ";
    cout <<buscaDuo(arreglo7,0,n7-1);


    return 0;
}
