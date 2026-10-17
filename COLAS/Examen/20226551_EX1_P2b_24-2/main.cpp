#include <iostream>
#include <iomanip>

using namespace std;

#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"
#include "BibliotecaCola/ElementoCola.h"

void  contabilizarVips(Cola&cola,int&vipsAtendidos,
    int&vipsNoAtendidos){

    for (int i=0;i<cola.longitud;i++) {
        ElementoCola usuario = desencolar(cola);
        if (usuario.prioridad == 1) {
            vipsAtendidos++;
        }
        encolar(cola,usuario);
    }
}

void insertarDespues(Cola&cola,NodoCola *puntero,NodoCola *nodo) {

    //COMO CARAJO INSERTO DESPUES ?? XD

    //Pues inserto al inicio papito lindo

    if (puntero == nullptr) {
        nodo->siguiente = cola.inicio;
        cola.inicio = nodo;
        if (cola.fin == nullptr) cola.fin = nodo;
    }else {
        nodo->siguiente = puntero->siguiente;
        puntero->siguiente = nodo;
        if (cola.fin == puntero) cola.fin = nodo;
    }
}

void encolarConPrioridad(Cola&cola,ElementoCola&clientes) {

    //1ero creamos un nuevo Nodito
    NodoCola*nuevo = new NodoCola;
    nuevo->elemento = clientes;
    nuevo->siguiente = nullptr;

    if (clientes.prioridad == 1) {
        if (cola.VIP != nullptr) {
            insertarDespues(cola,cola.VIP,nuevo);
            cola.VIP =  nuevo;
        }else {
            insertarDespues(cola,nullptr,nuevo);
            cola.VIP = nuevo;
        }
        return;
    }

    if (cola.fin == nullptr) {
        cola.inicio = nuevo;
        cola.fin = nuevo;
    }else {
        cola.fin->siguiente = nuevo;
        cola.fin = nuevo;
    }
    cola.longitud++;
}

int main() {

    Cola colaPrioridad;
    construir(colaPrioridad);

    //Prioridad 0 = no VIP;
    //Prioridad 1 = VIP;

    ElementoCola clientes[] {
      {1,0,15},
      {2,1,30},
      {3,0,45},
      {4,1,60},
      {5,0,75},
      {6,1,90}
    };

    int n= sizeof(clientes)/sizeof(clientes[0]);
    for (int i=0;i<n;i++) {
        encolarConPrioridad(colaPrioridad,clientes[i]);
    }

    imprimir(colaPrioridad);
    int vipsAtendidos=0, vipsNoAtendidos=0;

    cout << "RESULTADOS DE LA SIMULACION DEL DESPACHO DE ENTRADAS"<<endl;

    contabilizarVips(colaPrioridad,vipsAtendidos,vipsNoAtendidos);

    cout << "Clientes VIP atendidos   Clientes VIP no atendidos"<<endl;
    cout <<vipsAtendidos<<setw(20)<<vipsNoAtendidos<<endl;

    return 0;
}
