#include <iostream>

using namespace std;


// void merge(int*arreglo,int inicio,int medio,int fin) {
//
//     int longitud1, longitud2;
//
//     longitud1 = (medio - inicio) + 1;
//     longitud2 = (fin - medio);
//
//     int P[longitud1 +1]; //Aumento "un espacio" para el entero "muy grande"
//     int Q[longitud2 + 1];
//
//     //Ingresamos el valor muy grande
//     P[longitud1] = INT_MAX;
//     Q[longitud2] = INT_MAX;
//
//     //Copiamos los valores a los subarreglos auxiliares de P y A;
//
//     for (int i = inicio; i<= medio; i++) {
//         P[i - inicio] = arreglo[i];
//     }
//
//     //Copiamos los valores a los subarreglos auxiliares de Q y A;
//
//     for (int i = medio + 1; i <= fin; i++) {
//         Q[i -(medio + 1)] = arreglo[i];
//     }
//
//     //Ahora pasamos a la mezcla
//     int p = 0, q = 0;
//
//     for (int i=inicio;i <= fin;i++) {
//
//         if (P[p] < Q[q]) {
//             arreglo[i] = P[p++]; // Colocamos en p y luego aumentamos p en 1
//         }else {
//             arreglo[i] = Q[q++]; // Colocamos en q y luego aumentamos q en 1
//         }
//     }
//
// }


void merge(int*arreglo,int inicio, int medio,int fin) {

    int longitud1 = (medio - inicio) + 1;
    int longitud2 = fin - medio;

    int A[longitud1 + 1];
    int B[longitud2 + 1];

    A[longitud1] = INT_MAX;
    B[longitud2] = INT_MAX;


    for (int i=inicio; i <= medio; i++) {
        A[i - inicio] = arreglo[i];
    }

    for (int i = medio + 1;i<=fin;i++) {
        B[i - (medio +1)] = arreglo[i];
    }

    int p = 0, q = 0;

    //Procedemos a realizar la mezclasao
    for (int i=inicio;i<=fin;i++) {
        if (A[p]<B[q]) {
            arreglo[i] = A[p++];
        }else {
            arreglo[i] = B[q++];
        }
    }
}
void mergeSort(int*arreglo,int inicio,int fin) {

    //CASO BASE: Cuando solo tengamos un elemento en el subarreglo

    if (inicio == fin) {
        return;
    }

    //PARTE RECURSIVA
    int medio = (inicio + fin)/2;

    //MITAD DE LA IZQUIERDA
    mergeSort(arreglo, inicio,medio);

    //MITAD DE LA DERECHA
    mergeSort(arreglo, medio+1,fin);

    //MEZCLAMOS LOS SUBARREGLOS
    merge(arreglo,inicio,medio,fin);
}

int busquedaBinaria(int*arreglo,int k,int inicio,int fin) {
    //CASO BASE: Cuando se cruzan las posiciones inicial
    //           y final: es decir, que no se encuentra
    //           k en el arreglo
    if (inicio > fin) {
        return -1;
    }

    //PARTE RECURSIVA
    int medio = (inicio + fin) / 2;

    if (arreglo[medio] == k) {

        return medio;

    }else { // ANALIZAMOS QUE MITAD DEL ARREGLO DESCARTAMOS

        if (arreglo[medio] > k) {

            //SUB-ARREGLO DE LA IZQUIERDA
            return busquedaBinaria(arreglo,k,inicio,medio-1);
        }else {
            //SUB-ARREGLO DE LA DERECHA
            return busquedaBinaria(arreglo,k,medio+1,fin);
        }
    }


}

int main() {


    // ==== BUSQUEDA BINARIA ====

    int arreglo[]{1,5,7,12,14,18,21,31};

    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    int k = 7; //numero a buscar

    int posicion = busquedaBinaria(arreglo,k,0,n-1);

    if (posicion == -1) {
        cout << "El elemento no se encuentra en el arreglo."<<endl;
    }else {
        cout << "El elemento se encuentra en la posicion "<<posicion + 1<<endl;
    }
    cout << endl << endl;

    // ==== MERGE-SORT ====


    int arreglito[]{31,5,14,7,12,1,21,18};

    int tamanito = sizeof(arreglito)/sizeof(arreglito[0]);

    //MOSTRAMOS EL ARREGLO

    for (int i = 0; i < tamanito; i++) {
        cout << arreglito[i]<< " ";
    }
    cout << endl;

    mergeSort(arreglito,0,tamanito-1);

    for (int i=0;i<tamanito;i++) {
        cout << arreglito[i]<< " ";
    }
    cout << endl;


    return 0;
}
