#include <iostream>

using namespace std;

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"


bool validarSecuencia(char*secuencia,int n) {

    Pila pilaValidador;
    ElementoPila caracter;
    construir(pilaValidador);

    for (int i=0;i<n;i++) {

        caracter.letra = secuencia[i];
        //Si ingresa (letra mayuscula) -> apilamos
        if ('A'<=caracter.letra and caracter.letra<='Z') {
            apilar(pilaValidador,caracter);

            //Si sale (letra minuscula) -> desapilamos
        }else {
            //No puede salir un empleado que no haya ingresado.
            //Debia haber una mayuscula antes
            if (esPilaVacia(pilaValidador)) {
                return false;
            }
            //Verificamos que sea una minuscula lo que sigue
            //Cada salida corresponde al ultimo ingreso pendiente
            if (cima(pilaValidador).letra != caracter.letra - 'a'+'A') {
                return false;
            }

            desapilar(pilaValidador);
        }
    }

    //No debe quedar empleados dentro de la zona restringida
    if (not esPilaVacia(pilaValidador)) {
            return false;
    }
    return true;
}

void imprimir(char*secuencia,int n) {
    for (int i=0;i<n;i++) {
        cout << secuencia[i];
    }
    cout<<endl;
}

// Estrategia: una sola pila guarda las mayusculas (ingresos pendientes). Una
// mayuscula se apila. Una minuscula exige pila no vacia y que el tope sea su
// misma letra en mayuscula; si es asi se desapila ese tope. Al terminar, la
// secuencia es valida solo si no quedaron ingresos pendientes. Complejidad O(n).

int main() {

    char secuencia[]{'A','B','b','a'};

    int n = sizeof(secuencia)/sizeof(secuencia[0]);

    cout << "Secuencia: ";
    imprimir(secuencia,n);

    cout << "Salida: ";
    if (validarSecuencia(secuencia,n)) {
        cout << "Secuencia valida"<<endl;
    }else {
        cout << "Secuencia invalida"<<endl;
    }

    return 0;
}
