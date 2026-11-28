#include <iostream>

using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/ElementoArbolBinarioBusqueda.h"
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/funcionesCola.h"

//INCISO A

int comparar(int campo1a, int campo2a, int campo1b,int campo2b) {

    if (campo1a < campo1b) return -1;

    if (campo1a > campo1b) return 1;

    // campo1 empata: decide el campo2

    if (campo2a < campo2b) return -1;

    if (campo2a > campo2b) return 1;

    return 0; // las dos claves son iguales
}

// Estrategia: bajo desde la raÃ­z comparando la PK (campo1, luego campo2);
// si hallo una clave igual es duplicado, si llego a nullptr se puede insertar.

void verificarInsercion(ArbolBinarioBusqueda &arbol, int campo1, int campo2) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    while (nodo != nullptr) {

        int resultado = comparar(campo1,campo2,nodo->elemento.campo1, nodo->elemento.campo2);

        if ( resultado == 0 ) {
            cout << "Cannot insert duplicate key"<<endl;
            return;
        }

        if ( resultado < 0 ) {
            nodo = nodo->izquierda;
        }else {
            nodo = nodo->derecha;
        }
    }
    cout << "Ok"<<endl;
}


//INCISO B

NodoArbolBinarioBusqueda *buscarPK(ArbolBinarioBusqueda&arbol,
    int campo1, int campo2) {

    NodoArbolBinarioBusqueda *nodo = arbol.raiz;

    while (nodo != nullptr) {
        int resultado = comparar(campo1,campo2,nodo->elemento.campo1, nodo->elemento.campo2);

        if ( resultado == 0 ) return nodo;

        if ( resultado < 0) {
            nodo = nodo->izquierda;
        }else {
            nodo = nodo->derecha;
        }
    }
    return nullptr;
}

// Estrategia: armo la PK nueva (campo1, campo2), la busco en el ABB con la misma
// comparaciÃ³n (campo1 y luego campo2); si otro registro ya la tiene hay violaciÃ³n

void verificarActualizacion(ArbolBinarioBusqueda &arbol, int campo1Actual,
    int campo2Actual,int campo1Nuevo,int campo2Nuevo) {

    //Si la PK no cambia,, no puede chocar con otro registro

    if (comparar(campo1Actual,campo2Actual,campo1Nuevo,campo2Nuevo)==0) {
        cout << "Ok"<<endl;
        return;
    }

    if (buscarPK(arbol,campo1Nuevo, campo2Nuevo) != nullptr) {
        cout << "Violation of Primary Key constraint on update"<<endl;
    }else {
        cout << "Ok"<<endl;
    }
}

//INCISO C

bool puedeActualizar(ArbolBinarioBusqueda &arbol, int c1Actual, int c2Actual,
                     int c1Nuevo, int c2Nuevo) {
    if (comparar(c1Actual, c2Actual, c1Nuevo, c2Nuevo) == 0) return true;
    return buscarPK(arbol, c1Nuevo, c2Nuevo) == nullptr;
}

//Insertar con PK compuesta ( iterativo, siempre queda como hoja)

void insertarPK(ArbolBinarioBusqueda &arbol, ElementoArbolBinarioBusqueda elemento) {
    NodoArbolBinarioBusqueda *nuevo = new NodoArbolBinarioBusqueda;
    nuevo->elemento = elemento;
    nuevo->izquierda = nullptr;
    nuevo->derecha = nullptr;

    if (arbol.raiz == nullptr) { arbol.raiz = nuevo; return; }

    NodoArbolBinarioBusqueda *nodo = arbol.raiz, *padre = nullptr;
    int r = 0;
    while (nodo != nullptr) {
        padre = nodo;
        r = comparar(elemento.campo1, elemento.campo2,
                     nodo->elemento.campo1, nodo->elemento.campo2);
        nodo = (r < 0) ? nodo->izquierda : nodo->derecha;
    }
    if (r < 0) padre->izquierda = nuevo;
    else       padre->derecha = nuevo;
}

//Eliminar con PK compuesta

NodoArbolBinarioBusqueda *eliminarPK(NodoArbolBinarioBusqueda *nodo, int c1, int c2) {
    if (nodo == nullptr) return nullptr;

    int r = comparar(c1, c2, nodo->elemento.campo1, nodo->elemento.campo2);
    if (r < 0)      nodo->izquierda = eliminarPK(nodo->izquierda, c1, c2);
    else if (r > 0) nodo->derecha   = eliminarPK(nodo->derecha, c1, c2);
    else {
        if (nodo->izquierda == nullptr) {            // hoja o solo hijo derecho
            NodoArbolBinarioBusqueda *aux = nodo->derecha;
            delete nodo;
            return aux;
        }
        if (nodo->derecha == nullptr) {              // solo hijo izquierdo
            NodoArbolBinarioBusqueda *aux = nodo->izquierda;
            delete nodo;
            return aux;
        }
        // dos hijos: el sucesor es el mÃ­nimo del subÃ¡rbol derecho
        NodoArbolBinarioBusqueda *suc = nodo->derecha;
        while (suc->izquierda != nullptr) suc = suc->izquierda;
        nodo->elemento = suc->elemento;
        nodo->derecha = eliminarPK(nodo->derecha,
                                   suc->elemento.campo1, suc->elemento.campo2);
    }
    return nodo;
}

// Estrategia: ubico el registro por su PK actual. Si solo cambia el campo3 lo modifico
// ahÃ­ mismo (O(h)). Si cambia la PK valido con puedeActualizar; si es vÃ¡lida elimino el
// nodo y lo reinserto con la clave nueva, para que el ABB siga ordenado.
void actualizarRegistro(ArbolBinarioBusqueda &arbol, int c1, int c2,
                        int c1Nuevo, int c2Nuevo, int c3Nuevo) {
    NodoArbolBinarioBusqueda *nodo = buscarPK(arbol, c1, c2);
    if (nodo == nullptr) { cout << "El registro no existe" << endl; return; }

    if (comparar(c1, c2, c1Nuevo, c2Nuevo) == 0) {   // la PK no cambia
        nodo->elemento.campo3 = c3Nuevo;
        cout << "Ok" << endl;
        return;
    }

    if (!puedeActualizar(arbol, c1, c2, c1Nuevo, c2Nuevo)) {
        cout << "Violation of Primary Key constraint on update" << endl;
        return;
    }

    ElementoArbolBinarioBusqueda nuevo = nodo->elemento;
    nuevo.campo1 = c1Nuevo;
    nuevo.campo2 = c2Nuevo;
    nuevo.campo3 = c3Nuevo;

    arbol.raiz = eliminarPK(arbol.raiz, c1, c2);
    insertarPK(arbol, nuevo);
    cout << "Ok" << endl;
}

// INCISO D

// Recorre el ABB en preorden (recursivo) y encola cada nodo, contando cuÃ¡ntos son
void encolarNodos(NodoArbolBinarioBusqueda *nodo, Cola &cola, int &n) {
    if (nodo == nullptr) return;

    ElementoCola ec;
    ec.nodoArbol = nodo;
    encolar(cola, ec);
    n++;

    encolarNodos(nodo->izquierda, cola, n);
    encolarNodos(nodo->derecha, cola, n);
}

// Estrategia: solo uso una cola. Paso los nodos del ABB a la cola (recorrido recursivo)
// y comparo cada nodo contra los restantes rotando la cola. Si dos tienen igual
// (campo3, campo2) la nueva PK se repite: muestro la violaciÃ³n y paro.
void verificarCambioPK(ArbolBinarioBusqueda &arbol) {
    Cola cola;
    construir(cola);
    int n = 0;

    encolarNodos(arbol.raiz, cola, n);

    // Comparar cada nodo contra los que le siguen
    for (int i = 0; i < n - 1; i++) {
        ElementoCola x = desencolar(cola);
        int restantes = n - 1 - i;
        for (int j = 0; j < restantes; j++) {
            ElementoCola y = desencolar(cola);
            if (x.nodoArbol->elemento.campo3 == y.nodoArbol->elemento.campo3 and
                x.nodoArbol->elemento.campo2 == y.nodoArbol->elemento.campo2) {
                cout << "Violation of Primary Key constraint" << endl;
                return;                      // primer choque: no sigo
            }
            encolar(cola, y);                // devuelvo y al final: el orden se conserva
        }
    }
    cout << "Ok" << endl;
}

// Imprime el ABB en preorden con los 3 campos: (campo1 campo2 campo3)
void imprimirPreOrden(NodoArbolBinarioBusqueda *nodo) {
    if (nodo == nullptr) return;
    cout << "(" << nodo->elemento.campo1 << " " << nodo->elemento.campo2
         << " " << nodo->elemento.campo3 << ") ";
    imprimirPreOrden(nodo->izquierda);
    imprimirPreOrden(nodo->derecha);
}

int main() {

    ArbolBinarioBusqueda arbolito;
    construir(arbolito);

    // Cada fila es {campo3, campo1, campo2}; el orden debe coincidir con tu ElementoArbolBinarioBusqueda.h
ElementoArbolBinarioBusqueda elementoArbol[] {
    {10, 8, 5},
    {8, 20, 6},
    {15, 10, 3},
    {5, 10, 3},
    {10, 1, 7},
    {16, 8, 7}
};

    int n = sizeof(elementoArbol) / sizeof(elementoArbol[0]);

    for (int i = 0; i < n; i++) {
        insertarPK(arbolito, elementoArbol[i]);
    }

    cout << "Preorden inicial:" << endl;
    imprimirPreOrden(arbolito.raiz);
    cout << endl << endl;

    cout << "a) Verificar insercion" << endl;
    verificarInsercion(arbolito, 5, 10);              // Cannot insert duplicate key
    verificarInsercion(arbolito, 5, 11);              // Ok

    cout << endl << "b) Verificar actualizacion" << endl;
    verificarActualizacion(arbolito, 5, 10, 15, 10);  // Violation ... on update
    verificarActualizacion(arbolito, 5, 10, 5, 20);   // Ok

    cout << endl << "d) Cambiar PK a (campo3, campo2), arbol original" << endl;
    verificarCambioPK(arbolito);                      // Violation of Primary Key constraint

    cout << endl << "c) Actualizar (15 10 3) a (15 11 3)" << endl;
    actualizarRegistro(arbolito, 15, 10, 15, 11, 3);
    imprimirPreOrden(arbolito.raiz);
    cout << endl;

    cout << endl << "d) Cambiar PK a (campo3, campo2), arbol modificado" << endl;
    verificarCambioPK(arbolito);                      // Ok

    return 0;
}