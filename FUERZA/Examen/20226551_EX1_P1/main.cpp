#include <iostream>
#include <cmath>

using namespace std;

#include "Alerta.h"
#define CANT_ALERTAS 13

void imprimir(int*cromosoma,int cantAlertas,Alerta*alertas) {

    bool primero = true;

    for (int i=0;i < cantAlertas;i++) {

        if (cromosoma[i] == 1) {

            if (not primero) {
                cout <<" | ";
            }
            cout << alertas[i].codigo <<" P"<< alertas[i].prioridad;
            primero = false;
        }

    }

    cout<<endl;

}

//Verifica que no exista traslape ni violacion con la hora del almuerzo
bool horarioValido(int*cromosoma,int cantAlertas,Alerta*alertas) {

    int ocupado[24]{}; // ocupado[h] = 1 si la hora h ya está tomada, 0 si esta libre

    for (int i=0;i< cantAlertas;i++) {

        if (cromosoma[i] == 1) {

            int horaInicio = alertas[i].horaInicio;
            int horaFin = horaInicio + alertas[i].duracion;

            // 1 hora adicional para el reporte post-incidente
            if (alertas[i].prioridad == 1) {
                horaFin = horaFin + 1;
            }

            //Este for evalua las horas
            for (int h = horaInicio; h < horaFin; h++) {

                if (h < 8) return false;
                if (h >= 17) return false;
                if (h == 13) return false;//hora del almuerzo
                if (ocupado[h] == 1) return false; //Esto evalúa el traslape
                ocupado[h] = 1; // la hora evaluada ya será ocupada
            }
        }

    }

    return true;
}

void contarCantidades(int*cromosoma,int cantAlertas,Alerta*alertas,int&cantidadP1,int&cantidadP2,int&cantidadP3) {

    for (int i=0;i<cantAlertas;i++) {

        if (cromosoma[i]==1) {
            if (alertas[i].prioridad == 1) cantidadP1++;
            if (alertas[i].prioridad == 2) cantidadP2++;
            if (alertas[i].prioridad == 3) cantidadP3++;
        }
    }
}

void crearCromosoma(int valor,int*cromosoma,int cantAlertas) {

    for (int i=0;i<cantAlertas;i++) {
        cromosoma[i] = valor%2;
        valor /= 2;

        // cout << cromosoma[i]<<"  ";
    }
    // cout << endl;
}

/* Estrategia: fuerza bruta. Genero las 2^n combinaciones como cromosomas de 0/1
   (1 = la alerta se atiende). Primero filtro por la cantidad de alertas de cada
   prioridad y recién después valido el horario: turno 8-17,
   sin la hora 13 y sin traslapes (incluye la hora extra de las P1). */

void seleccionarCombinacion(Alerta*alertas, int cantAlertas,int P1,int P2,int P3) {

    int numCombinaciones = pow(2,CANT_ALERTAS) - 1;

    for (int valor = 0;valor <= numCombinaciones;valor++) {

        int cromosoma[CANT_ALERTAS]{};

        int cantidadP1 = 0,cantidadP2 = 0,cantidadP3 = 0;

        crearCromosoma(valor,cromosoma,cantAlertas);

        contarCantidades(cromosoma,cantAlertas,alertas,cantidadP1,cantidadP2,cantidadP3);

        if (cantidadP1 == P1 and cantidadP2 == P2 and cantidadP3 == P3) {

            //Procedemos a validar el horario
            if (horarioValido(cromosoma,cantAlertas,alertas)) {

                imprimir(cromosoma,cantAlertas,alertas);
            }
        }
    }
}

int main() {

    Alerta alertas[CANT_ALERTAS] {
        {1801,2,8,1},
        {1802, 1,  8, 1},
        {1803, 1,  9, 1},
        {1804, 3,  9, 3},
        {1805, 1, 10, 1},
        {1806, 1, 11, 1},
        {1807, 3, 12, 1},
        {1808, 1, 14, 1},
        {1809, 2, 14, 2},
        {1810, 3, 14, 1},
        {1811, 2, 15, 1},
        {1812, 3, 16, 1},
        {1813, 2, 16, 2}
    };

    int P1,P2,P3;

    cin >> P1 >> P2 >> P3;
    cout << "P1="<<P1<<",P2="<<P2<<",P3="<<P3<<endl;

    seleccionarCombinacion(alertas, CANT_ALERTAS,P1,P2,P3);

    return 0;
}
