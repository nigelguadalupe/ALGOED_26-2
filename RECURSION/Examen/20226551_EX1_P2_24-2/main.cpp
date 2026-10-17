#include <iostream>

using namespace std;

#define N 3

void imprimir(int imagen[N][N]) {

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << imagen[i][j] << " ";
        }
        cout << endl;
    }

}

void pintarImagen(int imagen[N][N],int posX,int posY,int colorEspecifico,
    int nuevoColor) {

    if (posX < 0 or posY < 0 or posX > N - 1 or posY > N - 1 or imagen[posX][posY] != colorEspecifico) {
        return;
    }

    //Procedemos a pintar
    imagen[posX][posY] = nuevoColor;

    if (posX - 1 >= 0 ) { //PINTA ARRIBA
        pintarImagen(imagen,posX-1,posY,colorEspecifico,nuevoColor);
    }

    if (posX + 1 < N) { //PINTA ABAJO
        pintarImagen(imagen,posX+1,posY,colorEspecifico,nuevoColor);
    }

    if (posY - 1 >= 0) { //PINTA IZQUIERDA
        pintarImagen(imagen,posX,posY-1,colorEspecifico,nuevoColor);
    }

    if (posY + 1 < N) { //PINTA DERECHA
        pintarImagen(imagen,posX,posY+1,colorEspecifico,nuevoColor);
    }
}

int main() {

    int imagen[N][N] {
        {1,1,1},
        {1,1,0},
        {1,0,1}
    };

    int posX = 1, posY = 1; //Posicion inicial ( donde hace click )
    int colorEspecifico;
    int nuevoColor = 2;


    //Obtengo el color inicial de la posicion de la que hizo click el usuario

    colorEspecifico = imagen[posX][posY];

    pintarImagen(imagen,posX,posY,colorEspecifico,nuevoColor);

    imprimir(imagen);

    return 0;
}
