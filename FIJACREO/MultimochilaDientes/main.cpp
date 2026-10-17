#include <iostream>
#include <cmath>

using namespace std;

#define CANT_DIENTES 8
#define CANT_TIPOS 4
#define CANT_CITAS 3
#define CANT_POSICIONES 4

#include "Diente.h"
#include "TipoDiente.h"

void imprimir(int*mejorCromosoma,Diente*dientes,int gananciaMaxima) {

    for (int i=1;i<=CANT_CITAS;i++) {
        for (int k = 0;k<CANT_DIENTES;k++) {

            if (mejorCromosoma[k] == i) {
                cout << "Cita: "<< i <<" Diente: "<<dientes[k].ubicacion<<endl;
            }
        }
    }
    cout <<"La ganancia maxima es: "<< gananciaMaxima<<endl;
}
bool validaCondicion(int*duracionActual,int*arrCitas) {

    for (int i=0;i<CANT_CITAS;i++) {
        if (duracionActual[i] > arrCitas[i]) {
            return false;
        }
    }
    return true;
}

void crearCromosoma(int*cromosoma,int valor) {

    for (int i=0;i<CANT_DIENTES;i++) {
        cromosoma[i] = valor%CANT_POSICIONES;
        valor /= CANT_POSICIONES;
    }
}

void llenarCromosoma(int*cromosoma,Diente*dientes,TipoDiente*tiposDientes,
    int*duracionActual,int&gananciaTotal) {

    for (int i=0;i<CANT_DIENTES;i++) {
        if (cromosoma[i]!=0) {

            int cita = cromosoma[i] - 1 ;

            int tipo = dientes[i].tipo;

            TipoDiente info = tiposDientes[tipo - 1];

            duracionActual[cita] += info.duracion*dientes[i].cantidadCaries;
            gananciaTotal += info.ganancia*dientes[i].cantidadCaries;
        }
    }
}
void resolver(Diente*dientes,TipoDiente*tiposDientes,int*arrCitas) {

    int numCombinaciones = pow(CANT_POSICIONES,CANT_DIENTES) - 1;

    int gananciaMaxima = 0;
    int mejorCromosoma[CANT_DIENTES]{};
    for (int valor = 0;valor <= numCombinaciones;valor++) {

        int gananciaTotal = 0;
        int duracionActual[CANT_CITAS]{};
        int cromosoma[CANT_DIENTES]{};

        crearCromosoma(cromosoma,valor);

        llenarCromosoma(cromosoma,dientes,tiposDientes,duracionActual,gananciaTotal);

        if (validaCondicion(duracionActual,arrCitas)) {

            //GENERAMOS LA GANANCIA MAXIMA
            if (gananciaTotal > gananciaMaxima) {
                gananciaMaxima = gananciaTotal;
                //Una vez sea la gannacia maxima necesitamos la combinatoria de dicha condicion

                for (int i=0;i<CANT_DIENTES;i++) {
                    mejorCromosoma[i] = cromosoma[i];
                }
            }
        }
    }
    imprimir(mejorCromosoma,dientes,gananciaMaxima);
}
int main() {

    Diente dientes[CANT_DIENTES] {
        {1,1,1,3},
        {2,1,1,1},
        {3,1,2,0},
        {4,1,3,1},
        {5,1,3,2},
        {6,1,4,1},
        {7,1,4,2},
        {8,1,4,3}
    };

    TipoDiente tiposDientes[CANT_TIPOS] {
        {1,5,20},
        {2,7,30},
        {3,10,35},
        {4,12,42}
    };

    int arrCitas[CANT_CITAS]{60,45,50};

    resolver(dientes,tiposDientes,arrCitas);

    return 0;
}
