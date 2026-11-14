#include <iostream>
#include <iomanip>

using namespace std;

#define M 6
#define N 8
#define P 0.7

int buscaFallados(char*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin ) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro]=='F') {
        return buscaFallados(arreglo,inicio,centro-1,cantidad+fin-centro+1);
    }else {
        return buscaFallados(arreglo,centro+1,fin,cantidad);
    }
}

int buscaTotales(char*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro]!='\0') {
        return buscaTotales(arreglo,inicio,centro-1,cantidad + fin - centro + 1);
    }else {
        return buscaTotales(arreglo,centro+1,fin,cantidad);
    }
}

void merge(char*arreglo,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    char A[longitud1 + 1];
    char B[longitud2 + 1];

    A[longitud1] = CHAR_MAX;
    B[longitud2] = CHAR_MAX;

    for (int i= centro ; i>= inicio ; i--) {
        A[i-inicio] = arreglo[i];
    }

    for (int i = centro + 1;i<=fin;i++) {
        B[i-(centro+1)] = arreglo[i];
    }

    int p = 0, q = 0;

    for (int i = inicio; i<=fin;i++) {
        if (A[p]< B[q]) {
            arreglo[i] = A[p++];
        }else {
            arreglo[i] = B[q++];
        }
    }
}

void mergeSort(char*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return;
    }

    int centro = (inicio + fin) / 2;
    mergeSort(arreglo,inicio,centro);
    mergeSort(arreglo,centro+1,fin);
    merge(arreglo,inicio,centro,fin);
}

// Búsqueda binaria: tras ordenar, los 'F' quedan al final del lote;
// si arreglo[centro]=='F' sumo de centro a fin y sigo a la izquierda.

int main() {

    //0 -> 0 , 1 -> F, 2 - > C
    //Ese era para un caso de ints

    char lote[M][N] {
        {'F','F','F','C','C','F'},
        {'C','F','C','C','C','F','C','F'},
        {'F','C','C','C','C','C','C','C'},
        {'C','C','C','C','C','F','C'},
        {'C','F','F','F','F','C'},
        {'C','C','F','C','F','C','C'}
    };

    for (int i = 0; i < M; i++) {
        mergeSort(lote[i],0,N-1);
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            cout<<lote[i][j]<<" ";
        }
        cout << endl;
    }

    cout << "Lote   Estado"<<endl;
    for (int i=0;i<M;i++) {

        int total = buscaTotales(lote[i],0,N-1,0);

        //Total = totalCorrectos + totalFallados

        int totalCorrectos = total - buscaFallados(lote[i],0,N-1,0);

        // cout << total << endl;
        // cout << totalCorrectos << endl;

        cout << i + 1<<setw(4)<< " ";

        if ((double)totalCorrectos/total >= P) {
            cout <<left<< " Aprobado "<<endl;
        }else {
            cout <<left<< " Rechazado "<<endl;
        }

    }

    return 0;
}