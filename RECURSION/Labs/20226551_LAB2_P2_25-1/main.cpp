#include <iostream>

using namespace std;

#define N 6
#define M 7

int buscarOro(int matriz[N][M],int posX,int posY, char direccion,int combustible,bool inicio) {

    bool vertical = (direccion == 'A')
}



int main() {

    int posX = 3;
    int posY = 2;
    int combustible = 4;

    int matriz[N][M] {
        {0,0,0,2,0,0,0},
        {0,0,2,0,0,0,0},
        {0,2,0,0,0,0,0},
        {2,0,0,0,1,0,0},
        {2,2,0,0,0,0,0},
        {0,0,0,2,0,0,0}
    };

    buscarOro(matriz,posX,posY,'D',combustible,true);

    return 0;
}
