#include <iostream>

using namespace std;

int maximo(int a,int b,int c) {

    if (a >= b and a >= c) return a;
    if (b >= a and b >= c) return b;
    //if (c >= a and c >= b) return c;
    //Si no es esos casos

    return c;
}

int encuentraCentroIncrementos(int*arreglo,int inicio,int centro,int fin) {

    int contadorIzquierda = 1;
    int contadorDerecha = 1;

    //Primero izquierda - > Arreglito[i-1] < Arreglito[i]
    for (int i=centro;i> inicio;i--) { // No puede tomar i >= inicio por el arreglo[i-1] puede contener basurita
        if (arreglo[i-1] < arreglo[i]) {
            contadorIzquierda++;
        }else {
            break;
        }
    }

    for (int i = centro + 1; i < fin;i++) {
        if (arreglo[i]<arreglo[i+1]) { // Lo mismo para este caso, no puede contener i <=fin porque puede contener basurita
            contadorDerecha++;
        }else {
            break;
        }
    }

    if (arreglo[centro]< arreglo[centro+1]) {
        return contadorIzquierda + contadorDerecha;
    }

    return 1;
}

int encuentraIncrementos(int*arreglo,int inicio,int fin) {

    if ( inicio == fin) {
        return 1;
    }
    int centro = (inicio + fin) / 2;

    int incrementoIzquierda = encuentraIncrementos(arreglo,inicio,centro);
    int incrementoDerecha = encuentraIncrementos(arreglo,centro+1,fin);
    int incrementoCentro = encuentraCentroIncrementos(arreglo,inicio,centro,fin);

    return maximo(incrementoIzquierda,incrementoDerecha,incrementoCentro);
}

int main() {

    int arreglo[]{10,20,15,10,12,10,13,18};
    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    int incrementos = encuentraIncrementos(arreglo,0,n-1);
    cout << "El intervalo maximo de incrementos de contagios es de ";
    cout << incrementos<< " dias lo que genera un indice de incrementos de ";
    cout << (double)incrementos/n;

    return 0;
}
