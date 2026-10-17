#include <iostream>

using namespace std;

#define N 10


int encontrarYVencerSuperFly(int ciudad[N][N],int posX,int posY,int robotActual,int poderActual,
    int poderes[4],char movimientos[4]) {

    //CASO BASE: se salió de la ciudad, ya no quedan robots
    if (posX < 0 or posY <0 or posX >= N or posY >= N or robotActual == 4) {
        return 0;
    }

    int nuevoX,nuevoY;
    if (movimientos[robotActual]=='D') {
        nuevoY = posY + 1;
        nuevoX = posX;


    }else {
        if (movimientos[robotActual]=='A') {
            nuevoY = posY;
            nuevoX = posX + 1;
        }
    }


    int valor = ciudad[nuevoX][nuevoY];

    if (valor == 0) {
        return encontrarYVencerSuperFly(ciudad,nuevoX,nuevoY,robotActual,poderActual,poderes,movimientos);
    }

    if (poderActual >= valor) {

        //Vencimos a Superfly

        if (valor == 50) {
            return 1;
        }
        return encontrarYVencerSuperFly(ciudad,nuevoX,nuevoY,robotActual,poderActual - valor,poderes,movimientos);
    }
    return encontrarYVencerSuperFly(ciudad,posX,posY,robotActual+1,poderes[robotActual + 1],poderes,movimientos);
}

int main() {

    //El movimiento será

    //Leonardo - Rafael - Donatello - Miguel Angel

    //Poderes de los robots

    //Movimientos de los robots : (D - Derecha, A - Abajo)

    int ciudad[N][N] {
        {0,0,42,0,35,0,0,10,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,27,0,0,0,0,50,0,0,0},
        {0,0,30,0,0,0,0,0,0,0},
        {0,0,0,0,38,0,0,42,0,0},
        {15,0,0,50,0,0,0,50,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,50,0,37,0,0,0},
        {0,18,0,17,0,0,0,0,50,0},
        {0,0,0,0,0,0,0,0,0,0},
    };
    int posX = 0;
    int posY = 0;
    int poderes[4]{75,58,65,80};
    char movimientos[4]{'D','A','D','D'};
    //Robot actual -> se representara como indices 0,1,2 y 3
    if (encontrarYVencerSuperFly(ciudad,posX,posY,0,poderes[0],poderes,movimientos)) {
        cout << "Las tortuninjas lograron vencer a SuperFly"<<endl;
    }else {
        cout << "Pa la otra sera "<<endl;
    }
    return 0;
}
