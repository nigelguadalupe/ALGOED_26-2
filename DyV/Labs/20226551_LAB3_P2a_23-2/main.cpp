#include <iostream>

using namespace std;

#define M 8
#define N 11

int buscaSolo(char*arreglo,int inicio,int fin) {

    if (inicio > fin) {
        return -1;
    }

    if (inicio == fin) {
        return inicio;
    }

    int centro = (inicio + fin) / 2;

    if (centro%2 ==0) {
        if (arreglo[centro]==arreglo[centro+1]) {
            return buscaSolo(arreglo,centro+2,fin);
        }else {
            return buscaSolo(arreglo,inicio,centro);
        }
    }else {
        if (arreglo[centro]==arreglo[centro-1]) {
            return buscaSolo(arreglo,centro+1,fin);
        }else {
            return buscaSolo(arreglo,inicio,centro);
        }
    }
}

int main() {

    char arreglo[M][N] {
        {'O','O','C','C','A','A','E','E','R','R','R'},
        {'C','C','A','A','R','R','E','E','B','B'},
        {'R','R','E','E','C','C','F','F','A','A'},
        {'E','E','F','F','A','A','A','B','B','R','R'},
        {'C','C','C','A','A','R','R','O','O','E','E'},
        {'O','O','C','C','A','A','R','R','E','E'},
        {'A','A','F','F','R','R','E','E','O','O'},
        {'E','E','A','A','O','O','B','B','F','F'}
    };

    for (int i=0;i<M;i++) {

        if (arreglo[i][N-1]!='\0') {
            int indiceSolo = buscaSolo(arreglo[i],0,N-1);
             cout <<"La fila "<< i+1<<" tiene un "<< arreglo[i][indiceSolo] <<" adicional."<<endl;
        }

    }


    return 0;
}
