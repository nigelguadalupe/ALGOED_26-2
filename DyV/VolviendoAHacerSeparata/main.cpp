#include <iostream>

using namespace std;

int mergeInversiones(int*arreglo,int inicio,int centro,int fin) {

    int longitud1 = centro - inicio + 1;
    int longitud2 = fin - centro;

    int A[longitud1 + 1];
    int B[longitud2 + 1];

    A[longitud1] = INT_MAX;
    B[longitud2] = INT_MAX;

    for (int i = inicio; i<=centro;i++) {
        A[i - inicio] = arreglo[i];
    }

    for (int i = centro + 1;i <= fin; i++) {
        B[i - (centro + 1)] = arreglo[i];
    }

    int p = 0, q = 0;

    //Contador de Inversiones
    int inversiones = 0;

    //Procedemos a realizar la mezclasaooo

    for (int i=inicio;i<=fin;i++) {

        if (A[p]<=B[q]) { // EL <= ES POR SI HAY REPETIDOS, si no hay repetidos entonces puede ir con <
            arreglo[i] = A[p++]; // SI SON IGUALES NO ES INVERSION
        }else { // CASO EN EL QUE A[p] > B[q]

            inversiones+= longitud1 - p; //todos los que quedan en A son mayores que B[q]

            arreglo[i] = B[q++];
        }
    }
    return inversiones;
}

int numeroInversiones(int*arreglo,int inicio,int fin) {

    //CASO BASE: Si solo hay un elemento entonces no hay inversiones

    if (inicio == fin) {
        return 0;
    }

    int centro = (inicio + fin) / 2;

    int izquierda = numeroInversiones(arreglo,inicio,centro);
    int derecha = numeroInversiones(arreglo,centro+1,fin);
    int medio = mergeInversiones(arreglo,inicio,centro,fin);

    return izquierda + medio + derecha;
}


int encontrarCima(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin)/2;

    if (arreglo[centro] < arreglo[centro+1]) {
        return encontrarCima(arreglo,centro+1,fin);
    }else {
        return encontrarCima(arreglo,inicio,centro);
    }
}

int sumaCentroMaxima(int*arreglo,int inicio,int centro,int fin) {

    int sumaIzquierda = INT_MIN;
    int sumaDerecha = INT_MIN;
    int suma=0;

    for (int i=centro;i>=inicio;i--) {
        suma += arreglo[i];

        if (suma > sumaIzquierda) {
            sumaIzquierda = suma;
        }
    }

    suma = 0;

    for (int i=centro+1;i<=fin;i++) {
        suma += arreglo[i];
        if (suma > sumaDerecha) {
            sumaDerecha = suma;
        }
    }

    return sumaIzquierda + sumaDerecha;
}

//Se debe hacer un análogo al merge Sort (;

int encontrarSumaMaxima(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return inicio;
    }

    int centro = (inicio + fin) / 2;

    int sumaIzquierda = encontrarSumaMaxima(arreglo,inicio,centro);
    int sumaDerecha = encontrarSumaMaxima(arreglo,centro+1,fin);
    int sumaCentro = sumaCentroMaxima(arreglo,inicio,centro,fin);
    return max(max(sumaIzquierda,sumaDerecha),sumaCentro);
}


/*
Caso 1: arreglo[centro] < arreglo[fin]. Centro sigue siendo candidato a menor.
Lo que está a la derecha de centro no puede ser menor, porque ese tramo va ascendiendo.

Descartas lo de la derecha y te quedas con (inicio, centro).

Caso 2: arreglo[centro] > arreglo[fin]. Centro no puede ser el menor, porque arreglo[fin] es menor que él.
Entonces el menor está a su derecha: la rotación (el salto hacia abajo) está entre centro y fin.
Descartas centro y todo lo anterior, y buscas (centro+1, fin).
*/

int encuentraMenor(int*arreglo,int inicio,int fin) {

    if (inicio == fin) {
        return arreglo[inicio];
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] < arreglo[fin]) {
        return encuentraMenor(arreglo,inicio,centro); // centro..fin es ascendente, centro puede ser el menor
    }else {
        return encuentraMenor(arreglo,centro+1,fin); // centro no es el menor, el salto está a la derecha
    }
}


int  cuentaUnos(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    if (arreglo[centro] == 1) {
        return cuentaUnos(arreglo,centro+1,fin,cantidad+centro-inicio+1);
    }else {
        return cuentaUnos(arreglo,inicio,centro-1,cantidad);
    }

}

int cuentaCeros(int*arreglo,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    //Si estamos en el 0 pues lo que hacemos es buscar esa "pared" donde se encuentra el 1
    if (arreglo[centro] == 0) {
        return cuentaCeros(arreglo,inicio,centro-1,cantidad+fin-centro+1);
    }else {
        return cuentaCeros(arreglo,centro+1,fin,cantidad);
    }

}


int buscaSolo(int*arr,int inicio,int fin) {

    if (inicio > fin) {
        return -1;
    }

    if (inicio == fin) {
        return inicio;
    }

    int centro = (inicio + fin) / 2;

    //Si el centro es par
    if (centro %2==0) {

        if (arr[centro] == arr[centro+1]) {
            return buscaSolo(arr,centro+2,fin);
        }else {
            return buscaSolo(arr,inicio,centro);
        }

    }else {

        if (arr[centro] == arr[centro-1]) {
            return buscaSolo(arr,centro+1,fin);

        }else {
            return buscaSolo(arr,inicio,centro);
        }

    }

}


int main() {


    //BUSCA SOLO :


    int arr[]{1,1,3,3,4,5,5,7,7,8,8};

    int n = sizeof(arr)/sizeof(arr[0]);

    int indiceSolite = buscaSolo(arr,0,n-1);

    cout << "El elemento solitario es: "<<arr[indiceSolite]<<endl;

    //CUENTA 0s

    int arr2[]{1,1,1,1,1};

    int n2 = sizeof(arr2)/sizeof(arr2[0]);

    cout << "La cantidad de 0s encontrados es: ";
    // 0 = cantidad
    cout << cuentaCeros(arr2,0,n2-1,0)<<endl;

    cout << "La cantidad de 1s encontrados es: ";

    cout << cuentaUnos(arr2,0,n2-1,0)<<endl;

    //ENCONTRAR EL ELEMENTO MINIMO DE UN ARREGLO ROTADO

    int arr3[]{5,6,7,8,9,10,2,3,4};

    int n3 = sizeof(arr3)/sizeof(arr3[0]);

    cout << "El elemento menor es: ";

    cout << encuentraMenor(arr3,0,n3-1)<<endl;

    //Suma maxima

    int arr4[]{-2,-5,6,-2,-3,1,5,-6};

    int n4 = sizeof(arr4)/sizeof(arr4[0]);

    cout << "La suma maxima es: ";
    cout << encontrarSumaMaxima(arr4,0,n4-1)<<endl;

    //Encontrar cima

    int arr5[]{8,10,20,80,100,200,400,500,3,2,1};

    int n5 = sizeof(arr5)/sizeof(arr5[0]);

    cout << "El elemento cima (maximo valor del arreglo): ";

    cout << encontrarCima(arr5,0,n5-1)<<endl;

    //Encontrar numero de inversiones

    //Una inversión es un par de elementos A[i] y A[j] tal que i < j y  A[i] > A[j].


    int arr6[]{5, 4, 3, 2, 1};

    int n6 = sizeof(arr6)/sizeof(arr6[0]);

    cout << "Inversiones 6: "<<numeroInversiones(arr6,0,n6-1)<<endl;

    return 0;
}
