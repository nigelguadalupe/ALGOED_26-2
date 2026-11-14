#include <iostream>

using namespace std;

#define N 6

int buscaSolo(int*arreglo,int inicio,int fin) {

    if (inicio > fin) {
        return -1;
    }

    if (inicio == fin) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin) / 2;

    if (centro%2==0) {
        if (arreglo[centro] == arreglo[centro+1]) {
            return buscaSolo(arreglo,centro+2,fin);
        }else {
            return buscaSolo(arreglo,inicio,centro);
        }
    }else {
        if (arreglo[centro] == arreglo[centro-1]) {
            return buscaSolo(arreglo,centro+1,fin);
        }else {
            return buscaSolo(arreglo,inicio,centro);
        }
    }

}

void merge(int*canarios,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int P[longitud1 + 1];
    int Q[longitud2 + 1];

    P[longitud1] = INT_MAX;
    Q[longitud2] = INT_MAX;

    for (int i = centro;i>=inicio;i--) {
        P[i-inicio] = canarios[i];
    }

    for (int i=centro+1;i<=fin;i++) {
        Q[i-(centro+1)] = canarios[i];
    }
    int p = 0, q = 0;
    for (int i = inicio;i<=fin;i++) {
        if (P[p]<Q[q]) {
            canarios[i] = P[p++];
        }else {
            canarios[i] = Q[q++];
        }
    }
}

void mergeSort(int*canarios,int inicio,int fin) {

    if (inicio == fin) {
        return;
    }

    int centro = (inicio + fin) / 2;

    mergeSort(canarios,inicio,centro);
    mergeSort(canarios,centro+1,fin);
    merge(canarios,inicio,centro,fin);

}

int main() {

    //Amarillo = 1, Rojo = 2, Blanco = 3, Negro = 4;
    //Bruno = 5, Agata = 6, Isabel = 7;

    int canarios[N][N] {

        {100,3,7,2,2,7},
        {5,100,3,1,5,3},
        {7,7,3,6,6,3},
        {7,4,100,7,2,4},
        {5,1,2,5,1,2},
        {6,100,7,4,7,4}

    };

    for (int i = 0; i < N; i++) { //Cumple complejidad O(nxnlog(n))

        mergeSort(canarios[i],0,N-1);

        int canarioSolo;

        if (canarios[i][N-1] == 100) {
            int cantidad = N - 1;
            canarioSolo = buscaSolo(canarios[i],0,cantidad-1);
        }else {
            canarioSolo = buscaSolo(canarios[i],0,N-1);
        }
        if (canarioSolo!=-1) {
            cout << canarioSolo <<endl;
        }else {
            cout << "Sin faltante "<<endl;
        }

    }

    // for (int i=0;i<N;i++) {
    //     for (int j=0;j<N;j++) {
    //         cout << canarios[i][j] << " ";
    //     }
    //     cout << endl;
    // }

    return 0;
}
