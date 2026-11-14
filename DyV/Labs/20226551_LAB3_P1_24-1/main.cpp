#include <iostream>

using namespace std;


int encuentraSumaCentroMin(int*arreglo,int inicio,int centro,int fin) {

    int suma = 0;
    int sumaIzquierda = INT_MAX;
    int sumaDerecha = INT_MAX;

    for (int i = centro ;i>=inicio;i--) {
        suma += arreglo[i];
        if (suma < sumaIzquierda) {
            sumaIzquierda = suma;
        }
    }

    suma = 0;

    for (int i = centro +1;i<=fin;i++) {
        suma += arreglo[i];
        if (suma < sumaDerecha) {
            sumaDerecha = suma;
        }
    }
    return sumaIzquierda + sumaDerecha;
}

int encuentraSumaMinima(int*arreglo,int inicio,int fin) {

    if ( inicio == fin) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin)/2;

    int sumaIzquierda = encuentraSumaMinima(arreglo,inicio,centro);
    int sumaDerecha = encuentraSumaMinima(arreglo,centro+1,fin);
    int sumaCentro = encuentraSumaCentroMin(arreglo,inicio,centro,fin);
    return min(min(sumaIzquierda,sumaDerecha),sumaCentro);
}


int main() {

    int arreglito[]{-4,5,6,-4,3,-1,-5,6};

    int n = sizeof(arreglito)/sizeof(arreglito[0]);

    cout << "ACUMULACION NEGATIVA MAS ALTA"<<endl;

    cout <<encuentraSumaMinima(arreglito,0,n-1);

    return 0;
}
