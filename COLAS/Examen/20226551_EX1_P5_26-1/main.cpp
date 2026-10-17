#include <iostream>

using namespace std;

#include "Bibliotecas/funcionesAuxiliares.h"

int main() {

    int N;

    cout << "Ingrese N:"<<endl;
    cin >> N;

    cout << "Para N="<<N<<",=>";

    generarBinario(N);

    return 0;
}
