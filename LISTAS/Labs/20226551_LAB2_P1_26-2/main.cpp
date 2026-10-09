#include <iostream>

using namespace std;

#include "BibliotecaLista/Lista.h"
#include "BibliotecaLista/funcionesLista.h"
#include "BibliotecaLista/Ingrediente.h"

void descuentoAlmacen(Ingrediente*ingredientesRequeridos,Ingrediente*stockAlmacen) {

    for (int i=0;i<20;i++) {
        for (int k=0;k<14;k++) {

            if (ingredientesRequeridos[i].codigoIngrediente!=0) {
                //Procedemos con el descuento
                if (ingredientesRequeridos[i].codigoIngrediente == stockAlmacen[k].codigoIngrediente) {

                    //Se descuentan las cantidades en stock

                    stockAlmacen[k].cantidad -= ingredientesRequeridos[i].cantidad;
                }
            }
        }
    }
}

bool puedeElaborarse(Ingrediente*ingredientesRequeridos,Ingrediente*stockAlmacen) {

    for (int i=0;i<20;i++) {

        bool existe = false;

        if (ingredientesRequeridos[i].codigoIngrediente!=0) {

            for (int k=0;k<14;k++) {
                if (ingredientesRequeridos[i].codigoIngrediente == stockAlmacen[k].codigoIngrediente) {
                    existe = true;

                    //Verificamos que el stock del almacenamiento sea mayor al de lo requerido sino, retorna falso
                    if (ingredientesRequeridos[i].cantidad > stockAlmacen[k].cantidad) {
                        return false;
                    }
                }
            }
          if (not existe) {
              return false;
          }
        }
    }

    return true;
}

void resolver(Lista&listaPostres,Ingrediente*stockAlmacen,int&preparables) {

    NodoLista* recorrido = listaPostres.inicio;
    NodoLista* anterior = nullptr;

    while (recorrido!=nullptr) {

        if (puedeElaborarse(recorrido->elemento.ingredientesRequeridos,stockAlmacen)) {

            descuentoAlmacen(recorrido->elemento.ingredientesRequeridos,stockAlmacen);
            preparables++;

            //Desenlace el nodo de su posicion actual
            NodoLista *encontrado = recorrido;
            recorrido = recorrido->siguiente; //Avanzamos un nodo

            if (anterior ==nullptr) {
                anterior = encontrado; // Es el primero
            }else {
                anterior->siguiente = recorrido; //Sacamos al encontrado
                encontrado->siguiente = listaPostres.inicio; // conectamos el encontrado al inicio
                listaPostres.inicio = encontrado; //Actualizamos el nuevo inicio que sera el encontrado
            }

            if (preparables == 3) break;
        }else {
            anterior = recorrido;
            recorrido = recorrido->siguiente;
        }
    }
}

int main() {

    Lista listaPostres;

    construir(listaPostres);

    insertarEnOrden(listaPostres,{"P001","Crema volteada",
        {{1002,810},{1003,990},
            {1101,15},{1201,12},{1301,400}}});

    insertarEnOrden(listaPostres,{"P002","Trufas de chocolate",
    {{1014,330},{1701,600},
        {1101,5}}});

    insertarEnOrden(listaPostres,{"P003","Keke de vainilla",
    {{1501,200},{1301,600},
        {1401,375},{1014,250},{1101,10}}});

    insertarEnOrden(listaPostres,{"P004","Profiterol",
    {{1501,100},{1401,125},
        {1201,4}}});

    insertarEnOrden(listaPostres,{"P005","Alfajores",
{{1401,188},{1302,40},
    {1501,250},{1101,15}}});

    insertarEnOrden(listaPostres,{"P006","Mousse de limon",
{{3001,10},{1002,330},
    {1004,270}}});


    cout << "Postres listado inicial:"<<endl;
    imprimir(listaPostres);

    int preparables=0;

    Ingrediente stockAlmacen[14] {
        {1401,5000},
        {1501,3500},
        {1201,40},
        {1601,2500},
        {1701,500},
        {1301,3000},
        {1302,1000},
        {1702,900},
        {1001,900},
        {1002,900},
        {1003,900},
        {1004,1800},
        {1101,100},
        {3001,10}
    };

    resolver(listaPostres,stockAlmacen,preparables);
    cout <<endl;
    cout << "Postres listado final:"<<endl;
    cout <<"Se pueden preparar: "<<preparables<< " postres"<<endl;


    imprimir(listaPostres);

    return 0;
}
