#include <iostream>

using namespace std;



int encontrarNuevoProducto(int*arreglo,int inicio,int fin,int numero,int respuesta) {

    if (inicio > fin) {

        return respuesta;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] > numero) {
        return encontrarNuevoProducto(arreglo,inicio,centro-1,numero,centro);
    }else {
        return encontrarNuevoProducto(arreglo,centro+1,fin,numero,respuesta);
    }

}

int encontrarPicoMaximo(int*arreglo,int inicio ,int fin) {

    if ( inicio == fin) {
        return inicio;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] < arreglo[centro+1]) {
        return encontrarPicoMaximo(arreglo,centro+1,fin);
    }else {
        return encontrarPicoMaximo(arreglo,inicio,centro);
    }

}

int main() {

    int ventas_original[]{20, 50, 80, 120, 200, 150, 90};

    int n_original = sizeof(ventas_original) / sizeof(ventas_original[0]);

    int ventas_nueva[]{10, 20, 30, 80, 150, 220, 250, 256, 300};

    int n_nueva = sizeof(ventas_nueva) / sizeof(ventas_nueva[0]);

    cout << "Pico de ventas_original: ";
    int pico = encontrarPicoMaximo(ventas_original,0,n_original-1);
    cout << "dia "<<pico<<" - valor "<<ventas_original[pico] <<endl;

    cout << "Primer día en ventas_nueva que supera el pico: ";
    int nuevo =  encontrarNuevoProducto(ventas_nueva,0,n_nueva-1,ventas_original[pico],-1);
    cout << "dia "<<nuevo<<" - valor "<<ventas_nueva[nuevo]<<endl;
    return 0;
}
