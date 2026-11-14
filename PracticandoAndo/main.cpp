#include <iostream>

using namespace std;

int cuentaUnos(int*arr,int inicio,int fin,int cantidad) {
    if (inicio > fin) {
        return cantidad;
    }
    int centro = (inicio + fin) / 2;

    if (arr[centro] == 1) {
        return cuentaUnos(arr,centro+1,fin,cantidad+centro-inicio+1);
    }else {
        return cuentaUnos(arr,inicio,centro-1,cantidad);
    }
}

int cuentaCeros(int*arr,int inicio,int fin,int cantidad) {

    if (inicio > fin) {
        return cantidad;
    }

    int centro = (inicio + fin) / 2;

    if (arr[centro] == 0) {
        return cuentaCeros(arr,inicio,centro-1,cantidad+fin-centro+1);
    }else {
        return cuentaCeros(arr,centro+1,fin,cantidad);
    }
}

int encontrarCima(int*arr,int inicio,int final) {

    if (inicio == final) {
        return arr[inicio];
    }
    int centro = (inicio + final) / 2;

    if (arr[centro] < arr[centro + 1]) {
        return encontrarCima(arr,centro+1,final);
    }else {
        return encontrarCima(arr,inicio,centro);
    }
}

int sumaMaximaCentro(int*arr,int inicio,int centro,int final) {

    int suma = 0;
    int sumaIzquierda = INT_MIN;
    int sumaDerecha = INT_MIN;

    for (int i=centro ; i >= inicio ; i--) {
        suma += arr[i];
        if (suma > sumaIzquierda) {
            sumaIzquierda = suma;
        }
    }
    suma = 0;
    for (int i = centro+1;i <= final; i++) {
        suma += arr[i];
        if (suma > sumaDerecha) {
            sumaDerecha = suma;
        }
    }
    return sumaIzquierda + sumaDerecha;
}

int sumaMaxima(int*arr,int inicio,int final) {
    if (inicio == final) {
        return arr[inicio];
    }

    int centro = (inicio + final) / 2;

    int sumaIzquierda = sumaMaxima(arr,inicio,centro);
    int sumaDerecha = sumaMaxima(arr,centro+1,final);
    int sumaCentro = sumaMaximaCentro(arr,inicio,centro,final);
    return max(max(sumaIzquierda,sumaDerecha),sumaCentro);
}

int elementoMinimo(int*arr,int inicio,int final) {
    if (inicio == final) {
        return arr[inicio];
    }

    int centro = (inicio + final) / 2;

    if (arr[centro] < arr[final]) {
        return elementoMinimo(arr,inicio,centro);
    }else {
        return elementoMinimo(arr,centro+1,final);
    }
}

void buscaSolo(int*arr,int inicio,int fin) {

    if (inicio > fin) {
        return;
    }

    if (inicio == fin) {
        cout << arr[inicio] << endl;
        return;
    }

    int centro = (inicio + fin) / 2;

    if (centro%2==0) {
        if (arr[centro] == arr[centro+1]) {
            buscaSolo(arr,centro+2,fin);
        }else {
            buscaSolo(arr,inicio,centro);
        }
    }else {
        if (arr[centro]==arr[centro-1]) {
            buscaSolo(arr,centro+1,fin);
        }else {
            buscaSolo(arr,inicio,centro);
        }
    }
}
int main() {

    //El objetivo es encontrar el elemento que aparece una sola vez.

    int arr[]{1,1,3,3,4,5,5,7,7,8,8};

    int n1 = sizeof(arr)/sizeof(arr[0]);

    cout << "El elemento que eta solito es: ";
    buscaSolo(arr,0,n1-1);


    //Dado un arreglo de 0s y 1s entonctrar los 0s y luego los 1s

    int arr2[]{1,1,1,0,0,0,0};

    int n2 = sizeof(arr2)/sizeof(arr2[0]);

    cout << "La cantidad de 0s es: ";
    cout << cuentaCeros(arr2,0,n2-1,0) <<endl;

    cout << "La cantidad de 1s es: ";
    cout << cuentaUnos(arr2,0,n2-1,0) << endl;

    //Dado un arreglo  rotado
    //Encontrar el elemento minimo
    int arr3[]{5,6,1,2,3,4};
    int n3 = sizeof(arr3)/sizeof(arr3[0]);

    cout << "El elemento minimo e pue: ";
    cout <<elementoMinimo(arr3,0,n3-1);

    cout << endl;

    int arr4[]{-2,-5,6,-2,-3,1,5,-6};
    int n4 = sizeof(arr4)/sizeof(arr4[0]);

    cout << "La suma maxima es: "<<sumaMaxima(arr4,0,n4-1)<<endl;


    int arr5[]{8, 10, 20, 80, 100, 200, 400, 500, 3, 2, 1};
    int n5 = sizeof(arr5)/sizeof(arr5[0]);
    cout << "El elemento cima es: "<<encontrarCima(arr5,0,n5-1);

    //Encontrar el numero de inversiones

    //Una inversión es un par de elementos A[i] y A[j] tal que i < j y
    //A[i] > A[j].



    return 0;
}
