//Fecha:  sábado 06 Setiembre 2025 
//Autor: Ana Roncal 

#ifndef LISTASIMPLEMENTEENLAZADA_ELEMENTOLISTA_H
#define LISTASIMPLEMENTEENLAZADA_ELEMENTOLISTA_H

#include "Ingrediente.h"
struct ElementoLista {
    char codigo[5];
    char nombre[20];
    struct Ingrediente ingredientesRequeridos[20];
};
#endif //LISTASIMPLEMENTEENLAZADA_ELEMENTOLISTA_H