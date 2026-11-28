#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/Letra.h"

void imprimirFila(char caracter,int n) {

    for (int i=0;i<n;i++) {
        cout << caracter;
    }
    cout<<endl;
}

void reporteFrecuencias(Letra*abecedario) {

    imprimirFila('=',46);
    cout << "REPORTE DE FRECUENCIAS DE PALABRAS EN EL POEMA"<<endl;
    imprimirFila('=',46);

    for (int i=0;i<26;i++) {
        cout << abecedario[i].letra<<": "<<endl;
        recorrerEnOrden(abecedario[i].arbol);
    }
}

int buscaLetra(Letra*abecedario,char letra) {

    int indice = letra - 'a';

    if (indice < 0 or indice >=26)return -1;

    return indice;
}

void leerArchivo(Letra*abecedario,const char*nombreArch) {

    ifstream arch (nombreArch,ios::in);

    if (not arch.is_open()) {
        cout << "El archivo no pudo abrirse "<<endl;
        exit(1);
    }

    string palabra;

    ElementoArbolBinarioBusqueda elemento;

    while (true) {
        arch >> palabra;
        if (arch.eof())break;

        // //Obtenemos el indice
        // int indice = palabra[0] - 'a'; // 'a' = 0, 'b' = 1, 'c' = 2, ..., 'z' = 25

        int indice = buscaLetra(abecedario,palabra[0]);

        if (indice != -1) {

            elemento.palabra = palabra;

            //OJTO AQUI !!!

            elemento.frecuencia = 1;

            //Procedemos a insertar la palabra en el abecedario[indice].arbol
            insertar(abecedario[indice].arbol,elemento);

        }

    }
}

void inicializarAbecedario(Letra*abecedario) {

    for (int i=0;i<26;i++) {
        abecedario[i].letra = 'a' + i;  // Inicializamos el abecedario ( da la letra de cada posicion )
        construir(abecedario[i].arbol); //  Inicializamos los 26 arboles
    }
}

int main() {

    //El enunciado indica que tendremos 26 arboles
    Letra *abecedario = new Letra[26];


    //1ero procedemos con la inicializasao
    inicializarAbecedario(abecedario);

    //2do procedemos con la lectura
    leerArchivo(abecedario,"volveran_las_oscuras_golondrinas.txt");

    //3ero procedemos con el reporte

    reporteFrecuencias(abecedario);

    //OPCIONAL >:D

    //Liberar memoria : primero los arboles, luego el arreglo

    for (int i=0;i<26;i++) {
        destruirArbolBinario(abecedario[i].arbol);
    }

    delete[] abecedario;

    return 0;
}
