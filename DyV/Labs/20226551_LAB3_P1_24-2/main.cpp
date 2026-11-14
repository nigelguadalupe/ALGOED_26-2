#include <iostream>

using namespace std;

void buscaEmpleado(int*arreglo,int inicio,int fin) {

    if (inicio > fin) {
        return;
    }

    if (inicio == fin) {
        cout << "El empleado que no ha salido es: "<< arreglo[inicio]<<endl;
        return;
    }

    int centro = (inicio + fin) / 2;

    if (centro %2 == 0) {
        if (arreglo[centro] == arreglo[centro + 1]) {
            buscaEmpleado(arreglo,centro+2,fin);
        }else {
            buscaEmpleado(arreglo,inicio,centro);
        }
    }else {
        if (arreglo[centro] == arreglo[centro - 1]) {
            buscaEmpleado(arreglo,centro + 1,fin);
        }else {
            buscaEmpleado(arreglo,inicio,centro);
        }
    }

}

void merge(int*arreglo,int inicio,int centro,int fin) {
    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int P[longitud1 +1];
    int Q[longitud2 +1];

    P[longitud1] = INT_MAX;
    Q[longitud2] = INT_MAX;

    for (int i = centro;i>= inicio;i--) {
        P[i-inicio] = arreglo[i];
    }

    for (int i = centro + 1;i<=fin;i++) {
        Q[i-(centro + 1)] = arreglo[i];
    }

    int p = 0, q = 0;

    for (int i = inicio ; i<=fin;i++) {
        if (P[p]<Q[q]) {
            arreglo[i] = P[p++];
        }else {
            arreglo[i] = Q[q++];
        }
    }
}

void mergeSort(int*arreglo, int inicio, int fin) {

    if (inicio == fin) {
        return;
    }
    int centro = (inicio + fin) / 2;

    mergeSort(arreglo,inicio,centro);
    mergeSort(arreglo,centro+1,fin);
    merge(arreglo,inicio,centro,fin);
}

// Divide y vencerás: con el arreglo ordenado, si el par de centro está alineado con su índice,
// el empleado sin salida está a la derecha; si no, en centro o a la izquierda.

int main() {
    int arreglo[]{1,6,3,4,5,6,3,7,5,4,3,1,7};

    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    mergeSort(arreglo, 0, n-1);

    for (int i=0;i<n;i++) {
        cout<<arreglo[i]<<" ";
    }

    cout << endl;

    buscaEmpleado(arreglo,0,n-1);
    return 0;
}
