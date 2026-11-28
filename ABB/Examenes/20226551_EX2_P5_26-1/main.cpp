#include <cstring>
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"

void autocompletarRecursivo(NodoArbolBinarioBusqueda*nodo,string&prefijo) {

    //CASO BASE, cuando el nodo apunta un nullptr
    if (esNodoVacio(nodo)) {
        return;
    }

    //Procedemos a realizar la comparación en pre orden
    //Compara desde el 0 hasta el tamanio del prefijo
    int comparacion = nodo->elemento.spanish.compare(0,prefijo.size(),prefijo);

    //Comparacion == 0 si contiene el prefijo, != 0 si no contiene el prefijo

    //Si se imprime en orden alfabetico -> la prioridad es ir a la izquierda

    //Es menor
    if (comparacion >= 0) {

        autocompletarRecursivo(nodo->izquierda,prefijo);

    }

    //Contiene el prefijo
    if (comparacion == 0) {
        imprimirNodo(nodo);
    }

    //Es mayor
    if (comparacion <= 0) {

        autocompletarRecursivo(nodo->derecha,prefijo);
    }

}

void autocompletar(ArbolBinarioBusqueda&arbol,string&prefijo) {

    autocompletarRecursivo(arbol.raiz,prefijo);
}

void leerArchivos(ElementoArbolBinarioBusqueda &elementos,ArbolBinarioBusqueda&arbol) {

    ifstream espaniol("spanish.txt", ios::in);
    ifstream ingles("english.txt", ios::in);
    ifstream frances("french.txt", ios::in);
    ifstream portugues("portuguese.txt", ios::in);

    if (not espaniol.is_open() or not ingles.is_open() or not frances.is_open() or not portugues.is_open()) {
        cout << "El archivo no se pudo abrir "<<endl;
        exit(1);
    }

    //Va leer cada archivo con su respectivo idioma en un solo elemento

    while (getline(espaniol,elementos.spanish) and getline(ingles,elementos.english)
        and getline(frances,elementos.french) and getline(portugues,elementos.portuguese)) {

        //Como el español es el dominante entonces conviene insertar con el español en el arbol
        insertar(arbol,elementos);

    }
}


int main() {

    ArbolBinarioBusqueda arbolito;

    construir(arbolito);

    string prefijo;

    //Español es el que manda

    cout << "Ingrese prefijo: "<<endl;
    cin >> prefijo;

    ElementoArbolBinarioBusqueda elementosArbol;

    //Cargamos los datos en los elementos de forma iterativa ( for )

    leerArchivos(elementosArbol,arbolito);

    //Proceso de autocompleatado

    autocompletar(arbolito,prefijo);

    //Cuando se menciona orden alfabetico -> quiere decir en en Orden
    // ( I -  R - D )

    return 0;
}
