#include <iostream>

using namespace std;

#define N 7

int encontrarCandidato(int servidor[N][N],int emisor,int receptor) {

    //CASO BACHE PAPOI
    if (receptor == N) { // Si el candidato es 7 entonces retornamos ese valor
        return emisor;
    }

    if (servidor[emisor][receptor]>0) {
        return encontrarCandidato(servidor,emisor,receptor+1);
    }else {
        return encontrarCandidato(servidor,receptor,receptor+1);
    }
}

int main() {

    int servidor[N][N] {
        {0,0,0,0,0,0,0},
        {10,0,20,30,0,20,40},
        {0,0,0,0,0,100,0},
        {0,0,0,0,0,80,0},
        {50,10,5,10,0,100,4},
        {100,0,0,0,0,0,0},
        {0,0,0,0,0,0,0}
    };

    //EL CANDIDATO  -> PUEDE SER 1,2,3 ... 7
    int posicion = encontrarCandidato(servidor,0,1);

    //PARA ESTE PROBLEMA PODEMOS USAR FOR -> Iteracion simple

    int cantidad1 = 0;
    int cantidad2 = 0;
    for (int i=0;i<N;i++) {

        if (servidor[posicion][i]>0) {
            cantidad1++;
        }

        if (servidor[i][posicion]>0) {
            cantidad2++;
        }
    }

    if (cantidad2 == 0 and cantidad1 == N - 1) {
        cout << "SkyNerd ha sido detectado en el servidor: "<< posicion + 1<<endl;
    }else {
        cout << "SkyNerd no esta en la red"<<endl;
    }

    return 0;
}