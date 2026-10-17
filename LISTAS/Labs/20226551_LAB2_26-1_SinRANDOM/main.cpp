#include <iostream>
using namespace std;

struct Carta {
    int numero;   // 1 a 13
    char palo;    // 'C', 'D', 'T' o 'E'
};

struct NodoBaraja {
    Carta carta;
    NodoBaraja *siguiente;
};

struct Baraja {
    NodoBaraja *inicio;
    NodoBaraja *fin;      // ultimo nodo: permite insertar al final en O(1)
    int longitud;
};

// Estrategia: se dejan los tres punteros de la baraja en estado vacio.
void construir(Baraja &baraja) {
    baraja.inicio = nullptr;
    baraja.fin = nullptr;
    baraja.longitud = 0;
}

// Estrategia: la baraja esta vacia cuando inicio es nullptr.
bool esBarajaVacia(const Baraja &baraja) {
    return baraja.inicio == nullptr;
}

// Estrategia: se crea un unico nodo (new solo se usa al crear la baraja) y se enlaza
// detras de fin, sin recorrer la lista. Si la baraja esta vacia, el nodo es inicio y fin.
void insertarCartaAlFinal(Baraja &baraja, Carta carta) {
    NodoBaraja *nuevo = new NodoBaraja;
    nuevo->carta = carta;
    nuevo->siguiente = nullptr;
    if (esBarajaVacia(baraja)) {
        baraja.inicio = nuevo;
    } else {
        baraja.fin->siguiente = nuevo;
    }
    baraja.fin = nuevo;
    baraja.longitud++;
}

// Estrategia: se reutiliza un nodo que ya existe (sin new). Se deja su siguiente en
// nullptr y se enlaza detras de fin en O(1). Funciona tambien con la baraja vacia.
void insertar_nodo_al_final(Baraja &baraja, NodoBaraja *nodo) {
    nodo->siguiente = nullptr;
    if (esBarajaVacia(baraja)) {
        baraja.inicio = nodo;
    } else {
        baraja.fin->siguiente = nodo;
    }
    baraja.fin = nodo;
    baraja.longitud++;
}

// Estrategia: el numero de palo (1 a 4) se traduce al caracter del palo en el orden C, D, T, E.
char obtenerPalo(int numeroPalo) {
    if (numeroPalo == 1) return 'C';
    if (numeroPalo == 2) return 'D';
    if (numeroPalo == 3) return 'T';
    return 'E';
}

// Estrategia: recursion sobre el numero. Caso base: numero pasa del maximo. Si no,
// se inserta la carta (numero, palo) y se llama con numero + 1.
void insertarNumeros(Baraja &baraja, char palo, int numero, int numeroMaximo) {
    if (numero > numeroMaximo) return;
    insertarCartaAlFinal(baraja, {numero, palo});
    insertarNumeros(baraja, palo, numero + 1, numeroMaximo);
}

// Estrategia: recursion sobre el palo. Caso base: palo pasa de la cantidad de palos.
// Si no, se insertan los numeros del palo actual y se llama con palo + 1.
void insertarPalos(Baraja &baraja, int palo, int cantidadPalos, int numeroMaximo) {
    if (palo > cantidadPalos) return;
    insertarNumeros(baraja, obtenerPalo(palo), 1, numeroMaximo);
    insertarPalos(baraja, palo + 1, cantidadPalos, numeroMaximo);
}

// Estrategia: se inicializa la baraja y se insertan recursivamente, palo por palo y
// numero por numero, las cartas en el orden C, D, T, E con numeros ascendentes.
void crear_baraja(Baraja &baraja, int cantidadPalos, int numeroMaximo) {
    construir(baraja);
    insertarPalos(baraja, 1, cantidadPalos, numeroMaximo);
}

// Estrategia: recursion con el nodo anterior al buscado. Se avanza un nodo por llamada
// hasta que posicion llega a 1, momento en que anterior->siguiente es el nodo a extraer.
// Se desconecta, y si era el ultimo se retrocede fin hasta anterior.
NodoBaraja *extraerRecursivo(Baraja &baraja, NodoBaraja *recorrido, int posicion) {
    if (posicion == 1) {
        NodoBaraja *extraido = recorrido->siguiente;
        recorrido->siguiente = extraido->siguiente;

        if (extraido == baraja.fin) {
            baraja.fin = recorrido;
        }

        extraido->siguiente = nullptr;
        baraja.longitud--;
        return extraido;
    }
    return extraerRecursivo(baraja, recorrido->siguiente, posicion - 1);
}

// Estrategia: se valida la posicion. Si es la primera, se mueve inicio (y fin si queda
// vacia). Si no, se delega a extraerRecursivo, que llega al nodo anterior de forma recursiva.
NodoBaraja *extraer_en_posicion(Baraja &baraja, int posicion) {
    if (posicion < 1 or posicion > baraja.longitud) {
        return nullptr;
    }
    if (posicion == 1) {
        NodoBaraja *extraido = baraja.inicio;
        baraja.inicio = extraido->siguiente;
        if (baraja.inicio == nullptr) {
            baraja.fin = nullptr;
        }
        extraido->siguiente = nullptr;
        baraja.longitud--;
        return extraido;
    }
    return extraerRecursivo(baraja, baraja.inicio, posicion - 1);
}

// Estrategia: la baraja tiene una zona pendiente (al inicio) y una zona barajada (al final).
// En cada llamada se calcula la posicion de forma circular con el salto (problema de Josefo):
// posicion = ((desde - 1) + (salto - 1)) % pendientes + 1. Se extrae esa carta de la zona
// pendiente y se envia al final. La siguiente cuenta empieza en esa misma posicion y la zona
// pendiente se reduce en una. Caso base: no quedan cartas pendientes.
void barajarRecursivo(Baraja &baraja, int pendientes, int salto, int desde) {
    if (pendientes == 0) return;
    int posicion = (desde - 1 + salto - 1) % pendientes + 1;
    NodoBaraja *nodo = extraer_en_posicion(baraja, posicion);
    insertar_nodo_al_final(baraja, nodo);
    barajarRecursivo(baraja, pendientes - 1, salto, posicion);
}

// Estrategia: se valida el salto y se inicia la recursion con todas las cartas pendientes
// y la cuenta empezando en la primera carta.
void barajar(Baraja &baraja, int salto) {
    if (salto < 1) {
        cout << "Salto invalido" << endl;
        return;
    }
    barajarRecursivo(baraja, baraja.longitud, salto, 1);
}

// Estrategia: se imprime el nodo actual y se continua con el siguiente (caso base: nullptr).
void imprimirRecursivo(NodoBaraja *nodo) {
    if (nodo == nullptr) return;
    cout << nodo->carta.numero << nodo->carta.palo;
    if (nodo->siguiente != nullptr) cout << " ";
    imprimirRecursivo(nodo->siguiente);
}

// Estrategia: si la baraja esta vacia se avisa; si no, se imprime recursivamente desde inicio.
void imprimir_baraja(const Baraja &baraja) {
    if (esBarajaVacia(baraja)) {
        cout << "BARAJA VACIA" << endl;
        return;
    }
    imprimirRecursivo(baraja.inicio);
    cout << endl;
}

// Estrategia: se baja recursivamente hasta el final y se libera cada nodo al volver,
// de modo que nunca se pierde el enlace al siguiente.
void destruirRecursivo(NodoBaraja *nodo) {
    if (nodo == nullptr) return;
    destruirRecursivo(nodo->siguiente);
    delete nodo;
}

// Estrategia: se destruyen los nodos recursivamente y la baraja queda vacia.
void destruir(Baraja &baraja) {
    destruirRecursivo(baraja.inicio);
    construir(baraja);
}

// ---------------------------- RETO OPCIONAL: mezcla faro ----------------------------

// Estrategia: se avanza recursivamente hasta el nodo que ocupa la posicion pedida.
NodoBaraja *nodoEnPosicion(NodoBaraja *nodo, int posicion) {
    if (posicion == 1) return nodo;
    return nodoEnPosicion(nodo->siguiente, posicion - 1);
}

// Estrategia: se avanza recursivamente hasta el ultimo nodo (siguiente nulo).
NodoBaraja *ultimoNodo(NodoBaraja *nodo) {
    if (nodo->siguiente == nullptr) return nodo;
    return ultimoNodo(nodo->siguiente);
}

// Estrategia: se toma un nodo de la primera mitad y se enlaza con el resultado de
// intercalar las dos listas con los papeles invertidos. Cuando una se acaba, se devuelve la otra.
NodoBaraja *intercalar(NodoBaraja *primera, NodoBaraja *segunda) {
    if (primera == nullptr) return segunda;
    NodoBaraja *siguientePrimera = primera->siguiente;
    primera->siguiente = intercalar(segunda, siguientePrimera);
    return primera;
}

// Estrategia: se corta la baraja en dos mitades (la primera lleva una carta mas si es impar),
// se intercalan recursivamente reutilizando los nodos y se recalcula fin.
void mezcla_faro(Baraja &baraja) {
    if (baraja.longitud < 2) return;
    int mitad = (baraja.longitud + 1) / 2;
    NodoBaraja *corte = nodoEnPosicion(baraja.inicio, mitad);
    NodoBaraja *segunda = corte->siguiente;
    corte->siguiente = nullptr;
    baraja.inicio = intercalar(baraja.inicio, segunda);
    baraja.fin = ultimoNodo(baraja.inicio);
}

// Estrategia: se cuentan los nodos recursivamente.
int contarNodos(NodoBaraja *nodo) {
    if (nodo == nullptr) return 0;
    return 1 + contarNodos(nodo->siguiente);
}

// Estrategia: es valida si la cantidad de nodos coincide con longitud y el ultimo nodo es fin.
bool validar_baraja(const Baraja &baraja) {
    if (esBarajaVacia(baraja)) {
        return baraja.fin == nullptr and baraja.longitud == 0;
    }
    return contarNodos(baraja.inicio) == baraja.longitud and ultimoNodo(baraja.inicio) == baraja.fin;
}

// ------------------------------------- PROGRAMA -------------------------------------

void imprimirTitulo(const char *titulo) {
    cout << "==============================" << endl;
    cout << titulo << endl;
    cout << "==============================" << endl;
}

int main() {
    Baraja baraja;
    int salto;

    cout << "Ingrese el salto de barajado: ";
    cin >> salto;
    cout << endl;

    crear_baraja(baraja, 4, 13);

    imprimirTitulo("BARAJA ORIGINAL");
    imprimir_baraja(baraja);
    cout << endl;

    barajar(baraja, salto);

    imprimirTitulo("BARAJADO");
    imprimir_baraja(baraja);
    cout << endl;

    destruir(baraja);

    imprimirTitulo("LIBERAR MEMORIA");
    imprimir_baraja(baraja);
    return 0;
}