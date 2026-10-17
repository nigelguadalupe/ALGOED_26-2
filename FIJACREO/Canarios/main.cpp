#include <iostream>

using namespace std;

#define N 10

// SOLUCIÓN: recursión que recorre la columna del candidato y su fila, O(n).
// El ancestral es la columna que dona a todos y la fila que no recibe de nadie más.
int verificarAncestral(int candidato, int indice, int aportes[N][N]) {

    if (indice == N) {
        return 1;
    }

    // El candidato debe donarle a todos (incluido él mismo):
    // aportes[indice][candidato] = lo que "indice" recibe del candidato
    if (aportes[indice][candidato] == 0) {
        return 0;
    }

    // El candidato no debe recibir de nadie más que de sí mismo:
    // aportes[candidato][indice] = lo que el candidato recibe de "indice"
    if (indice != candidato and aportes[candidato][indice] != 0) {
        return 0;
    }

    return verificarAncestral(candidato, indice + 1, aportes);
}

// SOLUCIÓN: eliminación de candidatos con recursión, O(n).
// "emisor" es el candidato actual, "receptor" es el canario que se compara con él.
int buscarCandidato(int aportes[N][N], int receptor, int emisor) {

    if (receptor == N) {
        return emisor;
    }

    // Si el emisor le dona al receptor, el candidato sigue vivo.
    // Si no, el emisor no puede ser el ancestral y el receptor pasa a ser el candidato.
    if (aportes[receptor][emisor] > 0) {
        return buscarCandidato(aportes, receptor + 1, emisor);
    } else {
        return buscarCandidato(aportes, receptor + 1, receptor);
    }
}

int main() {

    int aportes[N][N] {
        {100,0,50,40,30,20,30,0,80,0},
        {50,100,0,40,30,20,20,0,10,25},
        {80,30,100,40,30,0,30,20,10,60},
        {50,0,0,100,30,0,50,30,30,90},
        {50,10,10,10,100,0,10,50,10,50},
        {20,0,0,0,0,100,90,20,40,20},
        {0,0,0,0,0,0,100,0,0,0},
        {0,0,0,0,0,0,50,100,50,20},
        {20,0,0,40,0,0,90,0,100,10},
        {0,10,0,0,0,0,10,0,60,100}
    };

    //Procedemos a desarrollar el problema sacar la posicion

    int posicion = buscarCandidato(aportes,0,1);

    //DEBEMOS HACER UNA FUNCIÓN RECURISVA PARA EL FOR

    int validaAncestral = verificarAncestral(posicion,0,aportes);

    if (validaAncestral) {
        cout << "Para la matriz del ejemplo la solución es el canario "<<posicion<<endl;
    }else {
        cout << "-1"<<endl;
    }

    return 0;
}
