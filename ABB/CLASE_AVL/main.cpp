#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"

NodoArbolBinarioBusqueda * rotarIzquierda(NodoArbolBinarioBusqueda * nodo) {

    NodoArbolBinarioBusqueda *nuevaRaiz = nodo->derecha;

    nodo->derecha  = nuevaRaiz->izquierda;

    nuevaRaiz->izquierda = nodo;

    return nuevaRaiz;

}

NodoArbolBinarioBusqueda * rotarDerecha(NodoArbolBinarioBusqueda * nodo) {

    NodoArbolBinarioBusqueda *nuevaRaiz = nodo->izquierda;

    nodo->izquierda  = nuevaRaiz->derecha;

    nuevaRaiz->derecha = nodo;

    return nuevaRaiz;
}

int calcularFactorEquilibrio(NodoArbolBinarioBusqueda *nodo) {

    int alturaIzquierda = alturaRecursivo(nodo->izquierda);

    int alturaDerecha = alturaRecursivo(nodo->derecha);

    return alturaIzquierda - alturaDerecha;

}

NodoArbolBinarioBusqueda *  insertarEquilibradoRecursivo(NodoArbolBinarioBusqueda *nodo,
    ElementoArbolBinarioBusqueda &elemento) {

    if (esNodoVacio(nodo)) {

        //Cuando el nodo es null, creamos un nuevo nodo

        plantarNodoArbolBinario(nodo,nullptr,elemento,nullptr);
    }

    //Si es menor que la raiz

    if (elemento.numero < nodo->elemento.numero) {

        nodo->izquierda = insertarEquilibradoRecursivo(nodo->izquierda,elemento);

    }else {

        //Si es mayor que la raiz
        if (elemento.numero > nodo->elemento.numero) {

            nodo->derecha = insertarEquilibradoRecursivo(nodo->derecha,elemento);

        }else {
            //PARA EL CASO EN EL QUE SON IGUALES NO DEBO HACER NADA, SOLO RETORNAR EL NODO
            return nodo;
        }
    }
    //AQUI VIENE LA DIFERENCIA

    //Ahora vamos a ver si ese nodo que acabo de agregar genera un desequilibrio

    //Con la ayuda de la altura

    //RECORDAR : Un arbol es equilibrado si la diferencia de alturas es 1, o sea,
    //          la diferencia de alturas podría ser 1, 0 o -1. A la diferencia de alturas
    //          se le conoce como factor de equilibrio ( es aquella diferencia de alturas que hay desde un nodo para determinar si esta equilibrado o no )


    //VALORES PERMITIDOS PARA EL FACTO -> -1, 0 y 1

    // -1 : Alturas de Lado izquierdo sea menor que el lado derecho en 1
    //Ejm: 3 y 4 -> 3 - 4 = -1

    // 0 : Alturas de Lado izquierdo igual que el lado derecho
    //Ejm: 4 y 4 -> 4 - 4 = 0

    // 1 : Alturas de Lado izquierdo mayor que el lado derecho
    //Ejm 4 y 3 -> 4 - 3 = 1

    // ESTARÍA DESEQUILIBRADO cuando el FACTOR sea menor que menos 1 o mayo que 1





    int factorEquilibrio = calcularFactorEquilibrio(nodo);

    //Si el factor es mayor que 1 el desequilibrio estaría a la izquierda

    //SI HAY UN DESEQUILIBRIO A LA IZQUIERDA -> podemos tener dos casos

    //Una doble rotacion : Rotar hijo izquierdo del nodo hacia la izquierda
    //                     Rotar el nodo hacia la derecha (ESTO SIEMPRE SE HACE)

    if (factorEquilibrio > 1) {

        //Doble rotacion - Rotar Izquierda el hijo izquierdo
        int factorIzquierdo = calcularFactorEquilibrio(nodo->izquierda);

        if (factorIzquierdo < 0) {
            //Significa que si tiene hijo derecho
            nodo->izquierda = rotarIzquierda(nodo->izquierda);
        }

        //Rotar Derecha el nodo
        return rotarDerecha(nodo);

    }

    //Si el factor es menor que 1 el desequilibrio estaría a la derecha

    if (factorEquilibrio < -1){

        //Misma historia solo que al reves XD(DEL PRIMER CASO)

        //Doble rotacion - Rotar a la derecha el hijo derecho
        int factorDerecho = calcularFactorEquilibrio(nodo->derecha);

        if (factorDerecho > 0) {

            //Significa que si tiene un hijo izquierdo
            nodo->derecha = rotarDerecha(nodo->derecha);

        }

        //Rotar Izquierda el nodo
        return rotarIzquierda(nodo);
    }
    //Si no hubo rotacion regreso el nodo tal cual
    //Retornamos el nodo normal
    return nodo;

}


void insertarEquilibrado(ArbolBinarioBusqueda&arbolitoBB, ElementoArbolBinarioBusqueda&elementoBB) {

    arbolitoBB.raiz = insertarEquilibradoRecursivo(arbolitoBB.raiz,elementoBB);

}

int main() {

    int arreglo[]={25,15,40,10,30,50,8,35,32};

    int n = sizeof(arreglo)/sizeof(arreglo[0]);

    ArbolBinarioBusqueda arbolitoBB;

    construir(arbolitoBB);

    for (int i=0;i<n;i++) {

        ElementoArbolBinarioBusqueda elementoBB;

        elementoBB.numero = arreglo[i];

        insertarEquilibrado(arbolitoBB,elementoBB);

        cout << "Insertando: "<<elementoBB.numero<<endl;

        //Para saber si esta equilibrado en todo momento

        cout<< "Es equilibrado ?: "<<esEquilibrado(arbolitoBB)<<endl;

    }

    recorrerPreOrden(arbolitoBB);
    cout << endl;

    return 0;
}
