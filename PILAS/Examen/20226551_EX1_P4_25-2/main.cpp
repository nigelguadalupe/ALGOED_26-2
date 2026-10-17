#include <iostream>

using namespace std;

#define N 4
#define M 5

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"
#include "BibliotecaPila/ElementoPila.h"   // ElementoPila ahora debe tener: int numero; int indice;

/* Estrategia: uso una pila de barras con alturas crecientes (guardo la altura y el
   indice de columna). Si la altura actual es >= a la cima, apilo. Si es menor,
   desapilo la cima y calculo el area del rectangulo que usa esa altura: el ancho
   llega hasta la columna anterior a i y empieza despues del indice de la nueva
   cima (o desde 0 si la pila quedo vacia). Al terminar las columnas, vacio la pila
   con i = limiteColumna. Cada barra entra y sale una sola vez: O(m). */
int maxRectanguloHistograma(int alturas[M],int limiteColumna) {

    Pila pila;

    construir(pila);

    int maximaArea = 0;

    int i=0;

    while (i < limiteColumna) {

        ElementoPila elemento;

        elemento.numero = alturas[i];
        elemento.indice = i;

        //Si la pila esta vacia o la altura actual es mayor o igual que la cima, apilamos

        if (esPilaVacia(pila) or alturas[i] >= cima(pila).numero) {

            apilar(pila,elemento);
            i++;
        }else {
            //Calculamos area con la barra en la cima
            ElementoPila tope = desapilar(pila);

            int altura = tope.numero;
            int ancho;
            if (esPilaVacia(pila)) ancho = i;
            else ancho = i - cima(pila).indice - 1;
            int area = altura * ancho;
            if (area > maximaArea) {

                maximaArea = area;

            }

        }
    }

    //Quedan barras en la pila: sus rectangulos llegan hasta el final (i = limiteColumna)
    while (not esPilaVacia(pila)) {
        ElementoPila top = desapilar(pila);
        int altura = top.numero;
        int ancho;
        if (esPilaVacia(pila)) ancho = i;
        else ancho = i - cima(pila).indice - 1;
        int area = altura * ancho;
        if (area > maximaArea) maximaArea = area;
    }

    destruir(pila);

    return maximaArea;
}

/* Estrategia: recorro la matriz fila por fila y mantengo en alturas[] cuantos 1
   consecutivos hay hacia arriba en cada columna (si hay un 0 la altura vuelve a 0).
   Cada fila es un histograma: calculo su rectangulo maximo con la pila y me quedo
   con el mayor de todas las filas. Total O(n*m), un solo arreglo, sin recursion. */
void encontrarSolucion(int matriz[N][M],int&maxArea,int limiteFila,
    int limiteColumna) {

    int alturas[M]{};

    for (int i=0;i<limiteFila;i++) {

        for (int k=0;k<limiteColumna;k++) {

            if (matriz[i][k]==0) {
                alturas[k]=0;
            }else {
                alturas[k]++;
            }
        }

        int areaFila = maxRectanguloHistograma(alturas,limiteColumna);
        if (areaFila > maxArea) {
            maxArea = areaFila;
        }
    }
}

int main() {

    int matriz[N][M] {
        {1,1,1,0,0},
        {1,1,1,1,1},
        {1,1,1,1,1},
        {1,1,0,0,0}
    };


    int solucion=0;


    encontrarSolucion(matriz,solucion,N,M);

    cout << "La solucion sera:"<<solucion<<endl;

    cout << "Ya que el rectangulo maximo esta dado por "<<solucion<<" sectores."<<endl;


    return 0;
}