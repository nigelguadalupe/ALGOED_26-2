#include <cstring>
#include <fstream>
#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"

void reordenaFormacion(Lista&lista) {

    ifstream arch("posiciones.txt",ios::in);
    if (not arch.is_open()) {
        cout << "El archivo no se pudo abrir"<<endl;
        exit(1);
    }
    //Creaemos una "nueva lista"


    NodoLista *ptrNuevoInicio = nullptr;
    NodoLista *ptrNuevoFin = nullptr;
    char posicion[20]{};

    while (true) {
        arch.getline(posicion,20);
        if (arch.eof())break;

        NodoLista *recorrido = lista.inicio;

        NodoLista *anterior = nullptr;

        //El siguiente while será el que recorrera la lsita y formara
        // una nueva
        while (recorrido != nullptr) {

            //El nodo anterior varía


            if (strcmp(recorrido->elemento.posicion,posicion) == 0) {

                //Lo que haremos aqui es retener el nodo
                NodoLista *encontrado = recorrido;

                if (anterior == nullptr) {
                    lista.inicio = recorrido->siguiente;
                }else {
                    anterior->siguiente = recorrido->siguiente;
                }


                recorrido = recorrido->siguiente;

                encontrado->siguiente = nullptr;

                //Organizamos la nueva lista
                if (ptrNuevoFin == nullptr) {
                    ptrNuevoInicio = encontrado;
                    ptrNuevoFin = encontrado;
                }else {
                    ptrNuevoFin->siguiente = encontrado;
                    ptrNuevoFin = encontrado;
                }

            }else {
                anterior = recorrido;
                recorrido = recorrido->siguiente;
            }
        }
    }
    lista.inicio = ptrNuevoInicio;
    ptrNuevoFin->siguiente = nullptr;
}

int main() {

    Lista listaJugadores;

    construir(listaJugadores);

    insertarAlFinal(listaJugadores,{7,"Delantero"});
    insertarAlFinal(listaJugadores,{1,"Portero"});
    insertarAlFinal(listaJugadores,{5,"Defensa"});
    insertarAlFinal(listaJugadores,{8,"Mediocampo"});
    insertarAlFinal(listaJugadores,{9,"Delantero"});
    insertarAlFinal(listaJugadores,{3,"Defensa"});

    imprimir(listaJugadores);

    reordenaFormacion(listaJugadores);

    imprimir(listaJugadores);

    return 0;
}
