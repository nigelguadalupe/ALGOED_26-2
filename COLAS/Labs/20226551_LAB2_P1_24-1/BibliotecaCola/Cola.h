//Fecha:  sábado 06 Setiembre 2025 
//Autor: Ana Roncal 

#ifndef COLA_COLA_H
#define COLA_COLA_H
#include "NodoCola.h"
struct Cola {
    struct NodoCola * inicio;
    //Para la prioridad
    struct NodoCola * mayores;
    struct NodoCola * menores;
    struct NodoCola * fin;
    int longitud;
};
#endif //COLA_COLA_H