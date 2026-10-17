#include <iostream>

using namespace std;

#define N 10
#define M 10

void imprimir(char matriz[N][M]) {

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }
}
int encontrarArtefactos(char matriz[N][M],int posX,int posY,int alcance,int direccion) {

    int totalArtefactos = 0;

    if (posX < 0 or posX >= N or posY < 0 or posY >= M or alcance < 0) {
        return 0 ;
    }

    //Se encuentra en el centro
    if (direccion == 0) { // Arriba y abajo
        return encontrarArtefactos(matriz,posX,posY,alcance,1) +
            encontrarArtefactos(matriz,posX,posY,alcance,2);
    }

    if (matriz[posX][posY] == 'A') {
        totalArtefactos = 1;
    }

    matriz[posX][posY]= '*';

    if (direccion == 1) {

        return totalArtefactos + encontrarArtefactos(matriz,posX-1,posY,alcance-1,1) +
            encontrarArtefactos(matriz,posX-1,posY-1,alcance-1,1) +
            encontrarArtefactos(matriz,posX-1,posY+1,alcance-1,1);
    }else {
        return totalArtefactos + encontrarArtefactos(matriz,posX+1,posY,alcance-1,2) +
        encontrarArtefactos(matriz,posX+1,posY-1,alcance-1,2) +
            encontrarArtefactos(matriz,posX+1,posY+1,alcance-1,2);
    }
}

int main() {

    char matriz[N][M]{};

    matriz[3][3] = 'A';
    matriz[3][4] = 'A';
    matriz[4][5] = 'A';
    matriz[5][4] = 'A';
    matriz[5][7] = 'A';
    matriz[7][5] = 'A';

    int cantArtefactos;
    int posX=5,posY=5;
    int alcance = 3;

    cantArtefactos=encontrarArtefactos(matriz,posX,posY,alcance,0);

    cout << "El robot encontro "<<cantArtefactos<<" artefactos, realizando la siguiente busqueda."<<endl;

    imprimir(matriz);

    return 0;
}
