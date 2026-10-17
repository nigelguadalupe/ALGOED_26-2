#include <iostream>

using namespace std;


// Solución: recursividad (Hanoi con almacenes adyacentes).
// 1) Mover los n-1 menores de A a C (despejar A)
// 2) Mover el paquete n de A a B
// 3) Mover los n-1 menores de C a A (liberar C)
// 4) Mover el paquete n de B a C
// 5) Mover los n-1 menores de A a C (quedan sobre el mayor)


//En este caso estamos ante un hanoi con almacenes adyacentes

//Entonces podemos decir que la recursion mueve los paquetes menores
//y se imprimen los movimientos de los paquetes mayores

void noeshanoi(int n,char A,char B,char C) {

    if (n == 0)return; //Si se movieron todos los elementos pues termina la recursividad

    noeshanoi(n-1,A,B,C);

    cout<<"Mover el paquete "<<n<<" del almacen "<<A<<" hacia el almacen "<<B<<endl;

    noeshanoi(n-1,C,B,A);

    cout<<"Mover el paquete "<<n<<" del almacen "<<B<<" hacia el almacen "<<C<<endl;

    noeshanoi(n-1,A,B,C);
}

int main() {

    int n;

    cout << "Ingrese la cantidad de paquetes: X "<<endl;
    cin >> n;

    noeshanoi(n,'A','B','C');

    return 0;
}
