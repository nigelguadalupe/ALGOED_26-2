#include <iostream>
#include <iomanip>

using namespace std;

#include "Ciudad.h"

int busquedaBinariaLimiteSuperior(Ciudad*ciudades,int inicio,int fin,int distancia,int respuesta) {

    if (inicio > fin) {
        return respuesta;
    }

    int centro = (inicio+fin)/2;

    if (ciudades[centro].distancia > distancia) {
        return busquedaBinariaLimiteSuperior(ciudades,inicio,centro-1,distancia,centro);
    }else {
        return busquedaBinariaLimiteSuperior(ciudades,centro+1,fin,distancia,respuesta);
    }
}

int busquedaBinariaLimiteInferior(Ciudad*ciudades,int inicio,int fin,int distancia,int respuesta) {

    if (inicio > fin) {
        return respuesta;
    }

    int centro = (inicio + fin) / 2;

    if (ciudades[centro].distancia >= distancia) {
        return busquedaBinariaLimiteInferior(ciudades,inicio,centro-1,distancia,centro);
    }else {
        return busquedaBinariaLimiteInferior(ciudades,centro+1,fin,distancia,respuesta);
    }
}

void imprimir(Ciudad*ciudades,int limiteInferior,int limiteSuperior) {

    for (int i = limiteInferior; i <limiteSuperior; i++) {
        cout << left<< setw(10)<<ciudades[i].nombre ;
        cout<<':'<<ciudades[i].distancia<<" km."<< endl ;
    }

}

void merge(Ciudad*ciudades,int inicio,int centro,int fin) {
    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    Ciudad P[longitud1 + 1];
    Ciudad Q[longitud2 + 1];

    P[longitud1].distancia = INT_MAX;
    Q[longitud2].distancia = INT_MAX;

    for (int i = centro; i>= inicio; i--) {
        P[i-inicio] = ciudades[i];
    }

    for (int i=centro+1;i<=fin;i++) {
        Q[i-(centro+1)] = ciudades[i];
    }

    int p = 0,q = 0;

    for (int i=inicio;i<=fin;i++) {
        if (P[p].distancia<Q[q].distancia) {
            ciudades[i] = P[p++];
        }else {
            ciudades[i] = Q[q++];
        }
    }
}

void mergeSort(Ciudad*ciudades,int inicio,int fin) {

    if (inicio == fin) {
        return;
    }

    int centro = (inicio + fin) / 2;

    mergeSort(ciudades,inicio,centro);
    mergeSort(ciudades,centro+1,fin);
    merge(ciudades,inicio,centro,fin);
}

int main() {
    Ciudad ciudades[] {
        {"Lima",34},
        {"Cusco", 12},
        {"Arequipa", 67},
        {"Trujillo", 8},
        {"Piura", 45},
        {"Iquitos", 23},
        {"Tacna", 89},
        {"Puno", 5}
    };

    int n = sizeof(ciudades) / sizeof(ciudades[0]);

    cout << "Ciudades al inicio"<<endl;
    imprimir(ciudades,0,n);
    //Ordenamiento nlog(n)
    mergeSort(ciudades,0,n-1);
    cout<<endl;

    cout << "Ciudades ordenadas por distancia"<<endl;
    imprimir(ciudades,0,n);

    int D1,D2;
    cout <<"Ingrese rango inferior(D1) y superior(D2)"<<endl;
    cout << "Ingrese limite inferior:";
    cin >> D1;
    cout <<"Ingrese limite superior:";
    cin >> D2;

    cout << "Ciudades entre "<<D1<< "km y "<<D2<< "km"<<endl;
    //Se ingresa n como posible respuesta por si no se llega encontrar un limite inferior o superior

    int limiteInferior = busquedaBinariaLimiteInferior(ciudades,0,n-1,D1,n);

    //cout << limiteInferior<<endl;

    int limiteSuperior = busquedaBinariaLimiteSuperior(ciudades,0,n-1,D2,n);
    //cout << limiteSuperior << endl;


    int totalCiudades = limiteSuperior - limiteInferior;

    if (totalCiudades <= 0) {

        cout << "No hay ciudades en ese rango"<<endl;

    }else {
        imprimir(ciudades,limiteInferior,limiteSuperior);

        cout << "Total: "<<totalCiudades <<" ciudades"<<endl;
    }


    return 0;
}
