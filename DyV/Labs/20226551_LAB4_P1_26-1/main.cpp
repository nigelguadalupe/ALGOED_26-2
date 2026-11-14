#include <iostream>

using namespace std;


void contarPolos(char *almacen, int inicio, int fin, int *respuesta) {

    if (inicio == fin) {
        //Solo hay un polito
        for (int i = 0; i < 26; i++) {
            respuesta[i] = 0;
        }

        respuesta[almacen[inicio] - 'A'] = 1;
        return;
    }

    int centro = (inicio + fin) / 2;

    //cout << inicio << "   "<< centro << "   " <<fin << endl;

    int izquierda[26]{};

    int derecha[26]{};

    contarPolos(almacen,inicio,centro,izquierda);
    contarPolos(almacen,centro+1,fin,derecha);

    for (int i = 0; i < 26; i++) {
        respuesta[i] = izquierda[i] + derecha[i];
    }
}

int main() {
	
    char almacen[]{'A', 'F', 'B', 'F', 'F', 'C', 'C', 'F'};
    int n = sizeof(almacen) / sizeof(almacen[0]);

    int respuesta[26]{};

    contarPolos(almacen, 0, n - 1, respuesta);

    int mejor = 0;

    for (int i=0; i<26; i++) {

        //cout << respuesta[i] << endl;

        if (respuesta[i] > respuesta[mejor]) {
            mejor = i;
        }

    }

    cout << "Solucion:" << endl;

    char politoConMasUnidades = 'A' + mejor;

    cout << "Polos con mas unidades: "<<politoConMasUnidades << endl;

    cout << "Cantidad de polo: "<<respuesta[mejor] << endl;

    return 0;
    
}
