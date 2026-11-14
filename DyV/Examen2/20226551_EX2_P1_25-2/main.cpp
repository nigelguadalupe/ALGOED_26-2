#include <iostream>

using namespace std;

int buscaCarie(int*arreglo,int inicio,int fin,int T,int respuesta) {

    if (inicio > fin) {
        return respuesta;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro]<T) {
        return buscaCarie(arreglo,inicio,centro-1,T,centro);
    }else {
        return buscaCarie(arreglo,centro+1,fin,T,respuesta);

    }
}

// Estrategia: busqueda binaria (divide y venceras). Como el arreglo es decreciente,
// si D[centro] < T es un candidato: lo guardo y busco a la izquierda uno anterior;
// si no, todo lo de la izquierda es >= T y busco a la derecha.

int main() {

    int arreglo[]{98,95,93,90,72,60,55,50};
    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    int T = 80;

    int posicion = buscaCarie(arreglo,0,n-1,T,-1);

    if (posicion != -1) {
        cout << "Primera zona con caries clinica detectada en la posicion ";

        cout << posicion<<endl;

        cout << "Densidad Registrada: "<<arreglo[posicion]<<endl;
    }else {
        cout << "No se detecta caries clinica."<<endl;
    }

    return 0;
}
