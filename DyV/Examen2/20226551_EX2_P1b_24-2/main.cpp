#include <iostream>

using namespace std;

#include "Plato.h"

void ordenamientoRapido(Plato*platos,int inicio,int fin) {
    if (inicio == fin) {
        return;
    }
    
    int pivote = fin + 1;

    ordenamientoRapido(platos,inicio,pivote-1);
    ordenamientoRapido(platos,pivote+1,fin);

}

int main() {

    Plato platos[] {
      {"Lomo Saltado",50,30},
        {"Ceviche",40,35},
        {"Aji de Gallina",30,10},
        {"Causa Limeña",20,20},
        {"Arroz con Pollo",60,45}
    };

    int n = sizeof(platos)/sizeof(platos[0]);

    ordenamientoRapido(platos,0,n-1);
    
    return 0;
}
