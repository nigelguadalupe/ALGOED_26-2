#include <iostream>

using namespace std;

int cuentaCentroAnomalos(int *arreglo,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int A[longitud1 + 1];
    int B[longitud2 + 1];

    A[longitud1] = INT_MAX;
    B[longitud2] = INT_MAX;

    for (int i=inicio;i<=centro;i++) {
        A[i-inicio] = arreglo[i];
    }

    for (int i=centro+1;i<=fin;i++) {
        B[i-(centro+1)] = arreglo[i];
    }

    //Contadores
    int p = 0, q = 0, inversiones = 0;

    for (int i=inicio;i<=fin;i++) {
        if (A[p] <= B[q]) {
            arreglo[i] = A[p++];
        }else {
            inversiones += longitud1 - p; // INVERSIONEEES !!!
            arreglo[i] = B[q++];
        }
    }
    return inversiones;
}

int cuentaAnomalos(int*arreglo,int inicio,int fin) {
    //Si  solo hay un elemento entonces no hay anomalos
    if (inicio == fin) {
        return 0;
    }

    int centro = (inicio + fin) / 2;

    int anomaliasIzquierda = cuentaAnomalos(arreglo,inicio,centro);
    int anomaliasDerecha = cuentaAnomalos(arreglo,centro+1,fin);
    int anomaliasCentro = cuentaCentroAnomalos(arreglo,inicio,centro,fin);

    return anomaliasIzquierda + anomaliasCentro + anomaliasDerecha;
}


int main() {

    //Problema : Cuenta pares anómalos

    int arreglo[]{10,12,14,13,11,15};
    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    cout << "Para n = "<< n <<" dias."<<endl;
    cout << "Produccion : P = [";
    bool esPrimero = true;
    for (int i=0;i<n;i++) {

        if (not esPrimero) {
            cout << ',';
        }
        cout << arreglo[i];
        esPrimero = false;
    }
    cout <<"]"<<endl;
    cout << "Existen "<< cuentaAnomalos(arreglo,0,n-1)<<" pares anomalos."<<endl;
    return 0;
}
