#include <iostream>

using namespace std;

int encontrarCodigo(int*arreglo,int inicio,int fin,int codigoAlerta) {

    if (inicio > fin) {
        return -1;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] == codigoAlerta) {
        return centro;
    }

    if (arreglo[inicio] <= arreglo[centro]) { //Izquierda ordenada
        if (codigoAlerta >= arreglo[inicio] and codigoAlerta < arreglo[centro]) { //el codigo se encuentra en la izquierda
            return encontrarCodigo(arreglo,inicio,centro-1,codigoAlerta);
        }else {
            return encontrarCodigo(arreglo,centro+1,fin,codigoAlerta);
        }
    }else { //  arreglo[inicio] > arreglo[centro]
        //Derecha ordenada
        if (codigoAlerta > arreglo[centro] and codigoAlerta <= arreglo[fin]) { //el codigo se encuentra en la derecha
            return encontrarCodigo(arreglo,centro+1,fin,codigoAlerta);
        }else {
            return encontrarCodigo(arreglo,inicio,centro-1,codigoAlerta);
        }
    }
}

int main() {

    int arrRotado[]{300, 350, 400, 450, 500, 550, 600, 650, 100, 145, 190, 235, 280};

    int n = sizeof(arrRotado)/sizeof(arrRotado[0]);

    int codigoAlerta;

    cout << "Ingrese el codigo de alerta a buscar: ";
    cin >> codigoAlerta;
    cout << endl;
    int respuesta = encontrarCodigo(arrRotado,0,n-1,codigoAlerta);

    if (respuesta != -1) {
        cout << "Codigo de alerta "<<codigoAlerta<<" encontrado en la posicion "<<respuesta + 1<<endl;
    }else {
        cout << "Codigo de alerta "<<codigoAlerta<<" no encontrado."<<endl;
    }

    return 0;
}
