#include <iomanip>
#include <iostream>

using namespace std;

#define MAX 100

void mostrarBloque(int numero, int filaIni, int colIni, int filaFin, int colFin, int suma) {
    cout << "Bloque sospechoso " << numero << ":" << endl;
    cout << "Fila inicial: " << filaIni << endl;
    cout << "Columna inicial: " << colIni << endl;
    cout << "Fila final: " << filaFin << endl;
    cout << "Columna final: " << colFin << endl;
    cout << "Suma: " << suma << endl;
}


int sumarBloque(int trafico[MAX][MAX],int filaInicio,int columnaInicio,int filaFin,int columnaFin) {

    int suma = 0;

    for (int i = filaInicio;i <= filaFin;i++) {
        for (int k=columnaInicio;k <= columnaFin;k++) {
            suma += trafico[i][k];
        }
    }
    return suma;
}

void mostrarMatriz(int trafico[MAX][MAX],int F,int C) {

    cout << "Matriz evaluada:" <<endl;
    for (int i=0;i<F;i++) {
        for (int k=0;k<C;k++) {
            cout << left << setw(13)<<trafico[i][k] << " ";
        }
        cout << endl;
    }

}

void encontrarBloqueSospechoso(int trafico[MAX][MAX],int F,int C,int H,int W,int U) {

    int cantidad = 0;
    for (int i=0;i<F;i++) {
        for (int k=0;k<C;k++) {
            for (int alto = 1; alto <= H;alto++) {
                for (int ancho = 1; ancho <= W;ancho++) {

                    int filaFin = i + alto - 1;
                    int columnaFin = k + ancho - 1;

                    if (filaFin < F and columnaFin < C) {

                        int suma = sumarBloque(trafico,i,k,filaFin,columnaFin);

                        if (suma > U) {
                            cantidad++;
                            mostrarBloque(cantidad,i,k,filaFin,columnaFin,suma);
                        }
                    }
                }
            }
        }
    }
    if (cantidad == 0) {
        cout << "No se encontraron patrones sospechosos"<<endl;
    }
}

/* Estrategia: fuerza bruta. Fijo cada celda (i, j) como esquina superior izquierda
   y pruebo todas las alturas de 1 a H y todos los anchos de 1 a W. Si el bloque se
   sale de la matriz lo descarto; si no, sumo sus celdas y, si la suma supera U, lo
   cuento y lo muestro. Si al final no encontre ninguno, aviso que no hay patrones. */

int main() {

    int F = 3, C = 3, H=2, W=2, U=50;

    int trafico[MAX][MAX] {
        {1,2,3},
        {4,5,6},
        {7,8,9},
    };

    mostrarMatriz(trafico,F,C);
    cout<<"Altura maxima del bloque: "<< H<<endl;
    cout <<"Ancho máximo del bloque: "<<W<<endl;
    cout << "Umbral sospechoso: "<< U <<endl;

    encontrarBloqueSospechoso(trafico,F,C,H,W,U);

    return 0;
}
