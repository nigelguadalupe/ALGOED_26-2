#include <iostream>

using namespace std;

#define N 10

// 1 , 1 , 1 , 0 , 0 ,0

int encontrarDerecha(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }
    int centro = (inicio + fin) / 2;

    if (arreglo[centro]!=0) {
        return encontrarDerecha(arreglo,centro+1,fin,cantidad+centro-inicio+1);
    }else {
        return encontrarDerecha(arreglo,inicio,centro-1,cantidad);
    }
}

// 0 , 0 , 0 , 1 , 1 ,1
int encontrarIzquierda(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }
    int centro = (inicio + fin) / 2;

    if (arreglo[centro] != 0) {
        return encontrarIzquierda(arreglo,inicio,centro-1,cantidad+fin-centro+1);
    }else {
        return encontrarIzquierda(arreglo,centro+1,fin,cantidad);
    }

}


int encontrarMaximaPureza(int*arreglo,int inicio,int fin,int&maximoEstrato){

    if (inicio == fin) {
        maximoEstrato = inicio;
        return arreglo[inicio];
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] < arreglo[centro+1]) {
        return encontrarMaximaPureza(arreglo,centro+1,fin,maximoEstrato);
    }else {
        return encontrarMaximaPureza(arreglo,inicio,centro,maximoEstrato);
    }

}


int main() {

    int terreno[N][N] {
        {0,0,0,3,3,7,5,5,1,1},
        {8,8,10,9,9,5,4,4,2,0},
        {3,5,8,9,7,6,4,2,0,0},
        {9,7,7,4,4,4,2,0,0,0},
        {0,2,2,3,3,4,4,5,3,3},
        {0,0,0,0,0,0,2,3,4,5},
        {1,2,2,3,3,4,3,2,0,0},
        {0,0,0,0,0,0,3,5,5,7},
        {6,5,5,2,2,1,0,0,0,0},
        {3,2,2,0,0,0,0,0,0,0}
    };

    int n = sizeof(terreno)/sizeof(terreno[0]);

    int maximaPureza = INT_MIN;

    int x_maximaPureza = INT_MIN;
    int y_maximaPureza = INT_MIN;

    for (int i=0;i<N;i++) {

        int y = 0;
        int pureza = 0;

        pureza = encontrarMaximaPureza(terreno[i],0,n-1,y);
        if (pureza > maximaPureza) {
            maximaPureza = pureza;
            x_maximaPureza = i;
            y_maximaPureza = y;
        }

    }

    cout << "La maxima pureza de las muestras es: "<<maximaPureza<<" (encontrado en la muestra "<<x_maximaPureza+1;
    cout << ", en el estrato "<<y_maximaPureza+1<<")"<<endl;


    cout << "Las muestras con mayor cantidad de niveles con minerales son: ";

    int mayorCantidadNiveles = INT_MIN;

    bool esPrimero = true;

    for (int i = 0; i < N; i++) {

        int cantNiveles = 0;
        if (terreno[i][0]==0) {
            cantNiveles = encontrarIzquierda(terreno[i],0,n-1,0);
        }else if (terreno[i][N-1]==0) {
            cantNiveles = encontrarDerecha(terreno[i],0,n-1,0);
        }
        if (cantNiveles > mayorCantidadNiveles) {
            mayorCantidadNiveles = cantNiveles;
        }

    }

    for (int i = 0; i < N; i++) {

        int cantNiveles = 0;
        if (terreno[i][0]==0) {

            cantNiveles = encontrarIzquierda(terreno[i],0,n-1,0);

        }else if (terreno[i][N-1]==0) {

            cantNiveles = encontrarDerecha(terreno[i],0,n-1,0);

        }
        if (cantNiveles == mayorCantidadNiveles) {
            if (not esPrimero) {
                cout << " , ";
            }
            cout << i + 1;
            esPrimero = false;
        }

    }
    cout << " ambos con "<< mayorCantidadNiveles << " estratos de minerales"<<endl;

    return 0;
}
