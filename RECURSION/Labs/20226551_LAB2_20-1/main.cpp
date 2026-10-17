#include <iostream>

using namespace std;

#define N 5
#define M 5

int cargarMonticulos(int almacen[N][M],int posX,int posY,
    int limiteFila,int limiteColum) {

    //CASO BASE

    //Me queda una celda por recorrer

    if (posX == limiteFila - 1 and posY == limiteColum - 1) {
        cout << almacen[posX][posY]<< " ";
        return 1;
    }

    int i=0, contador = 0;

    //Si me queda UNA FILA por recorrer, la recorro

    if (posX == limiteFila - 1) {

        for (i = posY; i < limiteColum ; i++) {

            cout<< almacen[posX][i] << " ";

            contador++;
        }
        return contador;
    }


    //Si me queda UNA COLUMNA por recorrer, la recorro

    if (posY == limiteColum - 1) {
        for (i = posX; i < limiteFila; i++) {

            cout << almacen[i][posY] << " ";
            contador++;
        }
        return contador;
    }

    //Realizamos el recorrido del robotito

    // Derecha: posY = limiteColum - 1

    for (i = posY ; i <  limiteColum - 1 ; i++) {
        cout << almacen[posX][i] << " ";
        contador++;
    }

    //Abajo : posX = limiteFila - 1

    for (i = posX ; i < limiteFila - 1; i++) {
        cout << almacen[i][limiteColum - 1] << " ";
        contador++;
    }

    //Izquierda: posY = limiteColum - 1

    for (i = limiteColum - 1; i > posY; i --) {
        cout << almacen[limiteFila - 1][i] << " ";
        contador++;
    }

    //Arriba : posX = limiteFila - 1

    for (i = limiteFila - 1; i > posX; i --) {
        cout << almacen[i][posY] << " ";
        contador++;
    }

    //PARTE RECURSIVA
    return contador + cargarMonticulos(almacen,posX+1,posY+1,limiteFila - 1 ,limiteColum - 1);
}

int main() {

    //Problemita de la espiral

    int posInicialX = 0, posInicialY = 0;

    int almacen[N][M];
    int contador = 1;

    for (int i=0;i<N;i++) {
        for (int j=0;j<M;j++) {

            almacen[i][j] = contador++;
            cout << almacen[i][j] <<" ";
        }
        cout << endl;
    }
    cout << endl;

    int total = cargarMonticulos(almacen,posInicialX,posInicialY,N,M);

    cout << endl;

    cout << "Cantidad de monticulos reducidos : "<< total << endl;
    return 0;
}