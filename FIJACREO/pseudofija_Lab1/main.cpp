#include <iostream>
using namespace std;

#define N 5
#define M 5

void reponerCantidades(int matriz[N][M],int posX,int posY,int&cantMaxima) {

    int nuevoX=0,nuevoY=0;
    if (posX < 0 or posX >=  N or posY < 0 or posY >=  M) {
        return;
    }

    if (posY + 1 < M) {
        nuevoX = posX;
        nuevoY = posY + 1;

    }else{
        nuevoX = posX + 1;
        nuevoY = 0;
    }

    if (matriz[posX][posY] > cantMaxima) {
        cantMaxima = matriz[posX][posY];
    }

    reponerCantidades(matriz,nuevoX,nuevoY,cantMaxima);

    matriz[posX][posY] = cantMaxima - matriz[posX][posY];
}

void imprimir(int matriz[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }
}
int main() {

    int matriz[N][M] {
        {4,3,6,8,7},
        {6,3,8,4,10},
        {2,15,1,2,13},
        {5,1,10,11,2},
        {10,4,7,9,4}
    };

    int cantMaxima = 0;

    reponerCantidades(matriz,0,0,cantMaxima);

    cout << cantMaxima << endl;
    imprimir(matriz);



    return 0;
}