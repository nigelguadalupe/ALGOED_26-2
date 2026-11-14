#include <iostream>

using namespace std;

#define N 7
#define M 10

// b) ESTRATEGIA: ya conozco la columna de la bomba. Bajando por ESA columna los valores
// suben hasta la bomba y luego bajan (una cima), asi que hago la misma busqueda binaria
// pero comparando area[centro][columna] con area[centro+1][columna].
// Complejidad: O(log filas)
int buscaFila(int area[M][N], int columna, int inicio, int fin) {
    if (inicio == fin) return inicio;
    int centro = (inicio + fin) / 2;
    if (area[centro][columna] < area[centro + 1][columna]) return buscaFila(area, columna, centro + 1, fin);
    else return buscaFila(area, columna, inicio, centro);
}

int buscaCima(int*arreglo,int inicio,int fin,int&ubicacionBomba) {

    if (inicio == fin) {
        ubicacionBomba = inicio;
        return arreglo[inicio];
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro]<arreglo[centro+1]) {
        return buscaCima(arreglo,centro+1,fin,ubicacionBomba);
    }else {
        return buscaCima(arreglo,inicio,centro,ubicacionBomba);
    }

}

void hallarBombaMasAlta(int area[M][N], int& potenciaMaxima,int& ubicacionMaxima) {

    int potencia;
    int ubicacion;

    for (int i = 0; i< M;i++) {

        potencia = buscaCima(area[i],0,N-1,ubicacion);

        if (potenciaMaxima < potencia) {

            potenciaMaxima = potencia;
            ubicacionMaxima = ubicacion;

        }
    }
}

int main() {

    int area[M][N] {
        {0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0},
        {0,0,0,0,1,1,1},
        {0,0,0,0,1,2,2},
        {0,0,0,0,1,2,3},
        {0,0,0,0,1,2,2},
        {0,0,0,0,1,1,1},
        {0,0,0,0,0,0,0},
    };

    int potenciaMaxima = INT_MIN;
    int ubicacionColumna;
    //Potencia mas alta de las bombas lanzadas
    hallarBombaMasAlta(area,potenciaMaxima,ubicacionColumna);
    int ubicacionFila = buscaFila(area, ubicacionColumna, 0, M - 1);

    cout << "Para este juego de datos la potencia mas alta de bomba es "<< potenciaMaxima;
    cout << ", y la columna donde se ubica es "<<ubicacionColumna;
    cout<<". La fila con mayor impacto " << ubicacionFila<<endl;

    return 0;
}
