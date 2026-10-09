#include <iostream>

using namespace std;

#define N 5
#define M 6

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

void imprimirRobot(int socavones[N][M]) {

    // 1 -> movimiento del robot
    // -1 -> roca
    // 0 -> no pasa por ahi el robotito
    for (int i=0;i<N;i++) {
        for (int k=0;k<M;k++) {
            if (socavones[i][k]==0) {
                cout << ' ';
            }else if (socavones[i][k]==1) {
                cout << "R";
            }else if (socavones[i][k]==-1) {
                cout << "*";
            }
            cout<< " ";
        }
        cout << endl;
    }
}

void moverRobotMinero(int socavones[N][M],Pila&robotMinero,int posX,int posY) {

    //Procedemos a usar la pila para que el robot se pueda mover,
    //La pila guardara un historial de movimientos del robot

    while (not esPilaVacia(robotMinero)) {

        ElementoPila recorrido = cima(robotMinero);

        int fila = recorrido.fila;
        int columna = recorrido.columna;

        if (fila == N -1 and columna == M -1 )break;

        if (fila + 1 < N and socavones[fila+1][columna] == 0) {

            ElementoPila siguiente;
            siguiente.fila = fila +1;
            siguiente.columna = columna;
            apilar(robotMinero,siguiente);

            //Pintamos ese movimiento
            socavones[fila+1][columna] = 1;

        }else if (columna + 1 < M and socavones[fila][columna+1]==0){

            ElementoPila siguiente;
            siguiente.fila = fila;
            siguiente.columna = columna +1;
            apilar(robotMinero,siguiente);

            socavones[fila][columna+1] = 1;
        }else {
            desapilar(robotMinero);
        }
    }
}

int main() {

    //Usaremos una pila auxiliar

    Pila robotMinero;

    construir(robotMinero);

    int socavones[N][M] {
        {0,0,-1,0,0,-1},
        {0,0,0,0,0,0},
        {0,-1,0,-1,0,0},
        {0,-1,0,0,-1,0},
        {-1,0,0,0,0,0}
    };

    int posX = 0;
    int posY = 0;

    ElementoPila posicion;
    posicion.fila = posX;
    posicion.columna = posY;
    apilar(robotMinero,posicion);

    socavones[posX][posY] = 1;

    moverRobotMinero(socavones,robotMinero,posX,posY);

    imprimirRobot(socavones);
    return 0;
}
