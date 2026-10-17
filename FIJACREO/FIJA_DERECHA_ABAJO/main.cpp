#include <iostream>

using namespace std;
#define MAX 200

int encontrarPuntajeMaximo(int matriz[MAX][MAX],int posX,int posY,int N,int M) {

    int abajo = -999999999, derecha = -999999999;

    if (posX < 0 or posX >= N or posY < 0 or posY >= M) {
        return 0;
    }

    if (posX == N - 1 and posY == M - 1) {
        return matriz[posX][posY];
    }
    //PRIMERO DERECHA
    if (posY + 1 < M) {
        derecha = encontrarPuntajeMaximo(matriz,posX,posY+1,N,M);
    }

    //SEGUNDO ABAJO
    if (posX + 1 < N) {
        abajo = encontrarPuntajeMaximo(matriz,posX+1,posY,N,M);
    }

    if (derecha > abajo) {
        return matriz[posX][posY] + derecha;
    }

    return matriz[posX][posY] + abajo;
}

int main() {

    int N,M;


    int matriz[MAX][MAX]{};

    cin >> N >> M;

    for (int i=0;i<N;i++) {
        for (int j=0;j<M;j++) {
            cin >> matriz[i][j];
        }
    }
    cout << encontrarPuntajeMaximo(matriz,0,0,N,M)<<endl;

    return 0;
}
