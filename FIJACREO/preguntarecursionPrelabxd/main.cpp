#include <iostream>

using namespace std;

#define CANT_MAX 100

int hallarSumaMaxima(int matrizzzz[CANT_MAX][CANT_MAX],int posX,int posY,int N,int M) {

    int derecha = -999999, abajo = -999999;

    if (posX < 0 or posX >=N or posY < 0 or posY >= M) {
        return 0;
    }

    if (posX == N - 1 and posY == M - 1) {
        return matrizzzz[posX][posY];
    }

    if (posY + 1 < M) {
        derecha = hallarSumaMaxima(matrizzzz, posX, posY + 1, N, M);
    }

    if (posX + 1 < N) {
        abajo = hallarSumaMaxima(matrizzzz, posX+1, posY, N, M);
    }

    if (derecha > abajo) {
        return matrizzzz[posX][posY] + derecha;
    }

    return matrizzzz[posX][posY] + abajo;
}
int main() {

    int N, M;

    int matrizzzz[CANT_MAX][CANT_MAX];

    cin >> N >> M;



    for (int i=0;i<N;i++) {
        for (int j=0;j<M;j++) {
            cin >> matrizzzz[i][j];
        }
    }

    cout <<"La suma maxima es: "<<hallarSumaMaxima(matrizzzz,0,0,N,M) << endl;
    return 0;
}
