#include <iostream>

using namespace std;

int mergeInversiones(int*arreglo,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int A[longitud1 + 1];
    int B[longitud2 + 1];

    A[longitud1] = INT_MAX;
    B[longitud2] = INT_MAX;

    for (int i=inicio;i<=centro;i++) {
        A[i-inicio] = arreglo[i];
    }

    for (int i = centro + 1;i<=fin;i++) {
        B[i-(centro+1)] = arreglo[i];
    }

    //contadores
    int p = 0, q = 0, inversiones = 0;

    for (int i=inicio;i<=fin;i++) {

        if (A[p]<=B[q]) {
            arreglo[i] = A[p++];
        }else {
            //HAY INVERSIONES (;
            inversiones += longitud1 - p;

            arreglo[i] = B[q++];
        }
    }
    return inversiones;
}

int cuentaInversiones(int*arr,int inicio,int fin) {
    // Si solo hay un elemento entonces no hay inversiones papito lindo
    if (inicio == fin) {
        return 0;
    }

    int centro = (inicio + fin) / 2;

    int inversionesIzquierda = cuentaInversiones(arr,inicio,centro);
    int inversionesDerecha = cuentaInversiones(arr,centro+1,fin);
    int invercionesCentro = mergeInversiones(arr,inicio,centro,fin);

    return inversionesIzquierda + invercionesCentro + inversionesDerecha;
}


//Problema tipo contar inversiones - Pregunta 6 de la separata de ejercicios
int main() {

    int n;
    cout << "Datos de entrada:"<<endl;

    cin >> n;

    int arreglo[n];

    for (int i=0;i<n;i++) {
        cin >> arreglo[i];
    }

    // int arr[]{3,1,4,2,3,1,4,2};
    //
    // int n = sizeof(arr)/sizeof(arr[0]);

    cout << "Salida esperada:"<<endl;

    cout << "Cantidad de inversiones: "<<cuentaInversiones(arreglo,0,n-1)<<endl;

    return 0;
}
