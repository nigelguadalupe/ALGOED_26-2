#include <iostream>

using namespace std;

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

void encontrarFrecuenciaMaximaDuracion(int*frecuencias,int n,int&frecuenciaMaxima,int&duracion) {

    Pila pila;

    ElementoPila elemento;

    construir(pila);
    int tiempo = 1, area, intervalo, areaMaxima=0;

    //tiempo = 2

    while (tiempo <= n) {

        //CASO 1: pila vacia(al inicio, o si se vació después)

        if (esPilaVacia(pila)) {

            elemento.numero = tiempo;
            apilar(pila,elemento);
            tiempo++;

        }else {

            elemento = cima(pila);

            //CASO 2: La frecuencia actual no baja del tope

            //frecuencias[tiempo-1] = frecuencia actual

            //frecuencias[elemento.numero-1] = frecuencia del tiempo guardado en el tope

            if (frecuencias[tiempo-1] >= frecuencias[elemento.numero - 1]) {

                elemento.numero = tiempo;
                apilar(pila,elemento); // Se apila el tiempo actual
                tiempo++; // avanza


                //CASO 3: La frecuencia actual es MENOR que la del tope

            }else {

                //AQUI HAY UNA DESAFINACION ( BAJADA )

                //CUANDO LA FRECUENCIA ACTUAL ES MENOR QUE LA DEL TOPE

                elemento = desapilar(pila);

                intervalo = tiempo - elemento.numero;

                area = intervalo * frecuencias[elemento.numero-1]; // ancho x altura

                if (area > areaMaxima) { // VALIDA SI ES EL MEJOR HASTA AHORA 

                    frecuenciaMaxima = frecuencias[elemento.numero-1];
                    duracion = intervalo;
                    areaMaxima = area;
                }
            }
        }
    }

}




//Resolucion del problema Bad Sunny

int main() {
    //Datos ingresan al robot mediante un arreglo ( frecuencias )

    int frecuencias[]{1,2,1,4,5,6,4,5,2,2,1};

    int n = sizeof(frecuencias)/sizeof(frecuencias[0]);

    int frecuenciaMaxima=0,duracion=0;

    //Debemos hallar la frecuencia maxima y la duracion

    encontrarFrecuenciaMaximaDuracion(frecuencias,n,frecuenciaMaxima,duracion);

    cout << "Frecuencia maxima="<<frecuenciaMaxima;
    cout << "   Duracion="<<duracion<<endl;
    return 0;
}
