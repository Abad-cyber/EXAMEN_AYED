#include <iostream>
using namespace std;

// Struct para representar una tupla (fila, columna, valor)
// Este struct almacena la información de cada elemento no cero de la matriz
struct Tupla {
    int fila;
    int columna;
    int valor;
};
// Struct para representar un nodo en la lista enlazada
// Cada nodo contiene una tupla y un puntero al siguiente nodo
struct Nodo {
    Tupla dato;
    Nodo* siguiente;
};

class MatrizDispersa {
private:
    Nodo* cabeza;
    int filas;
    int columnas;

public:
    MatrizDispersa(int f, int c) : filas(f), columnas(c), cabeza(nullptr) {}

    // Función para agregar un elemento no cero a la matriz (al final de la lista)
    void agregarElemento(int fila, int columna, int valor) {
        if (valor != 0) {
            Nodo* nuevoNodo = new Nodo(); // Crear un nuevo nodo en memoria dinámica
            nuevoNodo->dato = {fila, columna, valor}; // Asignar la fila, columna y valor a la tupla del nodo
            nuevoNodo->siguiente = nullptr; // El nuevo nodo no tiene siguiente aún

            if (cabeza == nullptr) {
                cabeza = nuevoNodo; // El nuevo nodo se convierte en la cabeza
            } else {
                Nodo* actual = cabeza; // Empezar desde la cabeza
                while (actual->siguiente != nullptr) { // Avanzar hasta el último nodo
                    actual = actual->siguiente;
                }
                actual->siguiente = nuevoNodo; // Agregar el nuevo nodo al final
            }
        }
    }

    // Función para calcular la transpuesta de la matriz
    MatrizDispersa transpuesta() {
        MatrizDispersa transpuestaMatriz(columnas, filas);
        Nodo* actual = cabeza;
        while (actual != nullptr) { // Recorrer toda la lista
            // Para cada elemento, intercambiar fila y columna
            transpuestaMatriz.agregarElemento(actual->dato.columna, actual->dato.fila, actual->dato.valor);
            actual = actual->siguiente;
        }
        return transpuestaMatriz; // Devolver la nueva matriz transpuesta
    }

    // Función para mostrar la matriz dispersa
    void mostrar() {
        cout << "Elementos no cero de la matriz (" << filas << "x" << columnas << "):" << endl;
        Nodo* actual = cabeza; // Empezar desde la cabeza
        while (actual != nullptr) { // Recorrer toda la lista
            cout << "Fila: " << actual->dato.fila << ", Columna: " << actual->dato.columna << ", Valor: " << actual->dato.valor << endl;
            actual = actual->siguiente;
        }
        cout << endl;
    }
};

int main() {
    MatrizDispersa matriz(4, 4);
    matriz.agregarElemento(0, 2, 3);
    matriz.agregarElemento(1, 0, 22);
    matriz.agregarElemento(2, 1, 7);
    matriz.agregarElemento(2, 3, 5);
    matriz.agregarElemento(3, 3, 1);

    cout << "Matriz original:" << endl;
    matriz.mostrar();

    MatrizDispersa transpuesta = matriz.transpuesta();
    cout << "Matriz transpuesta:" << endl;
    transpuesta.mostrar();

    return 0;
}

