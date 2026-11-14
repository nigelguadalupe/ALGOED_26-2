#include <iostream>

using namespace std;

#define N 8
#define M 5

int buscaCima(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return inicio;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro]< arreglo[centro+1]) {
        return buscaCima(arreglo,centro+1,fin);
    }else {
        return buscaCima(arreglo,inicio,centro);
    }
}

int main() {

    int arreglo[N][M] {

        {1,2,3,2,1},
        {2,3,2,2,1},
        {1,2,2,5,3},
        {2,5,3,3,1},
        {2,2,3,2,1},
        {1,2,3,2,1},
        {3,5,2,1,1},
        {2,3,2,1,1}
    };

    for (int i=0;i<N;i++) {
        cout << "En la fila "<<i+1<<", el pasajero del asiento "<<buscaCima(arreglo[i],0,M-1)+1;
        cout <<" tiene el bocadito mas caro que sus 2 vecinos "<<endl;
    }

    return 0;
}
