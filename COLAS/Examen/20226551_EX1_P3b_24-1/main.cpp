#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/NodoCola.h"
#include "BibliotecaCola/funcionesCola.h"

void imprimirColita(Cola&cola) {


    for (int i=0;i<cola.longitud;i++){
        ElementoCola elementito = desencolar(cola);
        cout << elementito.numeroVuelo<<setw(10)<<' ';
        cout << elementito.hhLlegada<<":"<<elementito.mmLlegada<<setw(15)<<' ';
        cout << elementito.nuevahhLlegada<<":"<<elementito.nuevammLlegada<<endl;
        encolar(cola,elementito);
    }
}

void actualizaCola(Cola&colaAterrizaje,int n) {

    ElementoCola elementoActualizao;

    for (int i=0;i<n;i++) {
        elementoActualizao = desencolar(colaAterrizaje);
        if (elementoActualizao.numeroVuelo == 2101) {
            elementoActualizao.nuevahhLlegada = 00;
            elementoActualizao.nuevammLlegada = 15;
        }else if (elementoActualizao.numeroVuelo == 2105) {
            elementoActualizao.nuevahhLlegada = 02;
            elementoActualizao.nuevammLlegada = 10;
        }
        encolar(colaAterrizaje,elementoActualizao);
    }
}

void imprimirEncabezado() {
    cout << "Avion"<<setw(20)<<"Hora de llegada";
    cout << setw(25)<<"Nueva hora de llegada"<<endl;
}

bool verificador(ElementoCola&valorActual,ElementoCola&mayor,int reordenador) {

    if (reordenador == 0) {
        return (valorActual.hhLlegada*60+valorActual.mmLlegada) > (mayor.hhLlegada*60+mayor.mmLlegada);
    }

    if (reordenador == 1) {
        return (valorActual.nuevahhLlegada*60+valorActual.nuevammLlegada) > (mayor.nuevahhLlegada*60+mayor.nuevammLlegada);
    }

    return false;
}

void ordenaCola(Cola&colaAterrizaje,int n,int reordenador) {

    ElementoCola mayor, valorActual;

    if (n == 0 )return;
    mayor = desencolar(colaAterrizaje);

    for (int i=1;i<n;i++) {
        valorActual = desencolar(colaAterrizaje);
        if (verificador(valorActual,mayor,reordenador)) {

            encolar(colaAterrizaje,mayor);
            mayor = valorActual;
        }else {
            encolar(colaAterrizaje,valorActual);
        }
    }

    ordenaCola(colaAterrizaje,n-1,reordenador);
    encolar(colaAterrizaje,mayor);
}
int main() {
    Cola colaAterrizaje;

    construir(colaAterrizaje);

    ElementoCola aviones[] {
        {2101,00,55,00,55},
        {1102,01,45,01,45},
        {4111,00,30,00,30},
        {2105,01,22,01,22},
        {3108,05,25,05,25}
    };

    int n = sizeof(aviones)/sizeof(aviones[0]);

    for (int i=0;i<n;i++) {
        encolar(colaAterrizaje, aviones[i]);
    }

    //imprimir(colaAterrizaje);

    ordenaCola(colaAterrizaje,colaAterrizaje.longitud,0);

    cout <<setw(30)<<"AEROPUERTO AURORA"<<endl;
    cout<<"HORA DE LLEGADA:"<<endl;
    imprimirEncabezado();
    imprimirColita(colaAterrizaje);
    cout<<endl;
    actualizaCola(colaAterrizaje,colaAterrizaje.longitud);

    ordenaCola(colaAterrizaje,colaAterrizaje.longitud,1);

    cout<<"NUEVA HORA DE LLEGADA:"<<endl;
    imprimirEncabezado();
    imprimirColita(colaAterrizaje);

    return 0;
}
