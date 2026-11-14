#include <iostream>

using namespace std;

int busquedaBinaria(int*arreglo,int inicio,int fin,int codigoAlerta) {

    if (inicio > fin) {
        return  -1;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] == codigoAlerta) {
        return centro;
    }else {
        if (arreglo[centro] > codigoAlerta) {
            return busquedaBinaria(arreglo,inicio,centro-1,codigoAlerta);
        }else {
            return busquedaBinaria(arreglo,centro+1,fin,codigoAlerta);
        }
    }
}

int buscaMenor(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return inicio;
    }
    int centro = (inicio + fin) / 2;

    if (arreglo[centro] < arreglo[fin]) {
        return buscaMenor(arreglo,inicio,centro);
    }else {
        return buscaMenor(arreglo,centro+1,fin);
    }
}

int buscaIndiceCodigo(int*arreglo,int inicio,int fin,int codigoAlerta) {

    //Buscaremos el numero limite (pivote) que diferencia que es el "menor"

    int pivote = buscaMenor(arreglo,inicio,fin);

    if (codigoAlerta <= arreglo[fin]) {
        return busquedaBinaria(arreglo,pivote,fin,codigoAlerta);
    }else {
        return busquedaBinaria(arreglo,inicio,pivote-1,codigoAlerta);
    }
}


// busquedaBinaria: Estrategia: busqueda binaria clasica sobre un tramo ordenado.
// buscaMenor:      Estrategia: busqueda binaria; si arreglo[centro] < arreglo[fin], el menor esta
//                  en inicio..centro; si no, esta a la derecha (centro+1..fin).
// buscaIndiceCodigo: Estrategia: ubico el pivote (menor) y busco solo en el tramo donde
//                  puede estar el codigo: si <= arreglo[fin], de pivote a fin; si no, antes del pivote.

int main() {

    int arreglo[]{300,350,400,450,500,550,600,650,100,145,190,235,280};

    int n=sizeof(arreglo)/sizeof(arreglo[0]);

    int codigoAlerta;

    cout << "Ingrese el codigo de alerta a busca: ";
    cin >> codigoAlerta;
    int indice = buscaIndiceCodigo(arreglo,0,n-1,codigoAlerta);

    if (indice!=-1) {
        cout << "Codigo de alerta "<<codigoAlerta<<" encontrado en la posicion "<< indice +1 << endl;
    }else {
        cout << "Codigo de alerta "<< codigoAlerta<<" no encontrado."<<endl;
    }
    return 0;
}
