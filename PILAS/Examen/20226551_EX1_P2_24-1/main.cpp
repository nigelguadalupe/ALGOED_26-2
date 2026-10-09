#include <iostream>

using namespace std;

#include "BibliotecaPila/Pila.h"
#include "BibliotecaPila/funcionesPila.h"

//RESOLUCIÓN DE NAUTILUS

//  El problema es tipo O(n)
//  El algoritmo se plantea de la forma :
//  Cuando sube ->  apila y desapila todo
//  Cuando baja -> Solo apila

//ESTO NO ES O(nxn), NO es n cuadrado

void muestraMovimientoSubmarino(char*instrucciones,int n) {

    Pila pilaNautilus;

    ElementoPila posicion;

    construir(pilaNautilus);

    //ESTE FOR -> RECORRE LOS N ELEMENTOS
    for (int i=0;i<=n;i++) {

        posicion.numero = i+1;

        //Basicamente siempre vamos a apilar la posicion -> Sea bajando o subiendo siempre apilamos al inicio
        apilar(pilaNautilus,posicion);

        //SI ES EL ULTIMO EN LA PILA -> i == n
        //O Si es 'S' (SUBE) se desapila TODO

        if (i == n or instrucciones[i] == 'S') {

            //ESTE WHILE NO RECORRE LOS N ELEMENTOS POR CADA ELEMENTO DEL FOR

            //El while recorrio n veces para todo el for completo

            while (not esPilaVacia(pilaNautilus)) {
                cout << desapilar(pilaNautilus).numero<<" ";
            }

        }
    }
}

//La complejidad de este problema es O(2n) -> O(n)

int main() {

    //Creo un arreglo de instrucciones

    char instrucciones[]{'S','B','S','B','B','S','S'};
    int n = sizeof(instrucciones)/sizeof(instrucciones[0]);

    //cout << n<<endl;

    muestraMovimientoSubmarino(instrucciones,n);



    return 0;
}