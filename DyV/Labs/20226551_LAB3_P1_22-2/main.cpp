#include <iostream>
using namespace std;
#define N 30

// b) ESTRATEGIA: DyV. Hallo el menor de cada mitad y me quedo con el menor.
// Complejidad: O(n)
int menorPeso(int *pesos, int inicio, int fin) {
    if (inicio == fin) return pesos[inicio];
    int centro = (inicio + fin) / 2;
    int izq = menorPeso(pesos, inicio, centro);
    int der = menorPeso(pesos, centro + 1, fin);
    if (izq < der) return izq;
    else return der;
}

// c) ESTRATEGIA: DyV tipo merge sort. El mayor intervalo de dias con el menor peso esta
// en la mitad izquierda, en la derecha o cruzando el centro. Para el cruce, desde el centro
// avanzo a ambos lados mientras el peso sea el menor. Guardo el mejor intervalo (mejorIni,
// mejorFin) y solo lo reemplazo si el nuevo es estrictamente mas largo.
// Complejidad: T(n) = 2T(n/2) + O(n) = O(n log n)
void mayorIntervalo(int *pesos, int inicio, int fin, int menor, int &mejorIni, int &mejorFin) {
    if (inicio == fin) {
        if (pesos[inicio] == menor and mejorIni == -1) {
            mejorIni = inicio;
            mejorFin = inicio;
        }
        return;
    }
    int centro = (inicio + fin) / 2;
    mayorIntervalo(pesos, inicio, centro, menor, mejorIni, mejorFin);
    mayorIntervalo(pesos, centro + 1, fin, menor, mejorIni, mejorFin);

    // intervalo que cruza el centro
    if (pesos[centro] == menor and pesos[centro + 1] == menor) {
        int izq = centro, der = centro + 1;
        while (izq > inicio and pesos[izq - 1] == menor) izq--;
        while (der < fin and pesos[der + 1] == menor) der++;
        if (der - izq > mejorFin - mejorIni) {
            mejorIni = izq;
            mejorFin = der;
        }
    }
}

int main() {
    int pesos[N];
    cout << "Ingrese las evaluaciones del paciente dia por dia, desde el dia 1 al dia 30:" << endl;
    for (int i = 0; i < N; i++) cin >> pesos[i];

    int menor = menorPeso(pesos, 0, N - 1);
    int ini = -1, fin = -1;
    mayorIntervalo(pesos, 0, N - 1, menor, ini, fin);

    cout << "El menor peso fue de " << menor << ". El rango de dias en que lo obtuvo fue del ";
    cout << ini + 1 << " al " << fin + 1 << " (" << fin - ini + 1 << " dias)." << endl;
    return 0;
}