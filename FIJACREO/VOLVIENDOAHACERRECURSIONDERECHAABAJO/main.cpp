#include <iostream>

using namespace std;

#define CANT_MAX 200


int resolver(int matriz[CANT_MAX][CANT_MAX],int posX,int posY,int N,int M) {

    int derecha = -999999;
    int abajo = -999999;

    if (posX < 0 or posX >= N or posY < 0 or posY >= M) {
        return 0;
    }

    if (posX == N - 1 and posY == M - 1) {
        return matriz[posX][posY];
    }

    if (posY + 1 < M) {
        derecha = resolver(matriz,posX,posY+1,N,M);
    }
    if (posX + 1 < N) {
        abajo = resolver(matriz,posX+1,posY,N,M);
    }

    if (derecha > abajo) {
        return matriz[posX][posY] + derecha;
    }
    return matriz[posX][posY] + abajo;
}
int main() {


    int N,M;

    int matriz[CANT_MAX][CANT_MAX]{};

    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> matriz[i][j];
        }
    }

    int sumaMaxima=0;
    sumaMaxima = resolver(matriz,0,0,N,M);
    cout << sumaMaxima << endl;
    return 0;
}
