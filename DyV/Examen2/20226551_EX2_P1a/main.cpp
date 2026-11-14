#include <iostream>

using namespace std;

#include "Lote.h"

int encontrarLoteFinal(Lote*lotes,int inicio,int fin,int numero,int respuesta) {

    if (inicio > fin)return respuesta;

    int centro = (inicio + fin) / 2;

    if (lotes[centro].cantidad == numero) {
        return encontrarLoteFinal(lotes,centro+1,fin,numero,lotes[centro].lote);
    }else {

        if (lotes[centro].cantidad < numero) {

            return encontrarLoteFinal(lotes,centro+1,fin,numero,respuesta);
        }else {
            return encontrarLoteFinal(lotes,inicio,centro-1,numero,respuesta);
        }

    }
}

int encontrarLoteInicial(Lote*lotes,int inicio,int fin,int numero,int respuesta) {

    if (inicio > fin )return respuesta;

    int centro = (inicio + fin) / 2;

    if (lotes[centro].cantidad == numero) {
        return encontrarLoteInicial(lotes,inicio,centro-1,numero,lotes[centro].lote);
    }else {
        if (lotes[centro].cantidad < numero) {
            return encontrarLoteInicial(lotes,centro+1,fin,numero,respuesta);
        }else {
            return encontrarLoteInicial(lotes,inicio,centro-1,numero,respuesta);
        }
    }
}

int main() {

    Lote lotes[] {
        {15872,3},
        {15865,4},
        {15866,4},
        {14357,6},
        {14365,6},
        {14368,6},
        {14370,6},
        {19258,8},
        {19260,8}
    };

    int n = sizeof(lotes)/sizeof(lotes[0]);

    int cantidad[]{3,6,8};

    for (int i=0;i<sizeof(cantidad)/sizeof(cantidad[0]);i++) {

        int numero = cantidad[i];

        cout << "Para encontrar los lotes de "<<numero<<" productos:"<<endl;

        cout << "Lote inicial: "<<encontrarLoteInicial(lotes,0,n-1,numero,-1)<<endl;
        cout << "Lote final: "<<encontrarLoteFinal(lotes,0,n-1,numero,-1)<<endl;
    }


    return 0;
}
