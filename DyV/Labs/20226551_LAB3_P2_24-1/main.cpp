#include <iostream>

using namespace std;

int encuentraCima(int*arreglo,int inicio,int fin) {

    if (inicio == fin ) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin)/2;

    //Buscamos la cima (:
    if (arreglo[centro] > arreglo[centro+1]) {
        return encuentraCima(arreglo,inicio,centro);
    }else {
        return encuentraCima(arreglo,centro+1,fin);
    }
}

int encuentraRadiacion(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    //Tengo CEROS Y NEGATIVOS A LA IZQUIERDA
    if (arreglo[centro] <= 0) { // Condicion para irme a la derecha porque tengo los positivos mayores a cero
        return encuentraRadiacion(arreglo,centro+1,fin,cantidad+centro-inicio+1); // derecha
    }else {
        return encuentraRadiacion(arreglo,inicio,centro-1,cantidad); // izquierda
    }
}

int main() {

    int arreglo[]{0,-1,0,-1,0,1,1,2,2,3,2,2,1,1};
    //int arreglo[]{-1,0,-1,0,1,1,2,2,3,3,4,3,3,2,2,1,1};
    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    int limiteInicial = encuentraRadiacion(arreglo,0,n-1,0);
    cout << "La radiacion empieza a ";
    cout <<limiteInicial<<" km.";
    cout << "Potencia maxima ";
    cout <<encuentraCima(arreglo,limiteInicial,n-1)<< " megatones."<<endl;
    return 0;
}
