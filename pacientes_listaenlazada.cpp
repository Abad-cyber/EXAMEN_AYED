#include <iostream>
#include <string>
using namespace std;

// Struct para representar un paciente
// Contiene el nombre y la prioridad (1: alta, 2: media, 3: baja)
struct Paciente {
    string nombre;
    int prioridad;
    void mostrar() {
        cout << "Nombre: " << nombre << ", Prioridad: " << prioridad << endl;
    }
};

// Nodo para la lista enlazada
struct Nodo {
    Paciente dato;
    Nodo* siguiente;
};

// Clase para la Lista Enlazada Ordenada
class ListaOrdenada {
private:
    Nodo* cabeza;

public:
    ListaOrdenada() : cabeza(nullptr) {}

    // Función para insertar un paciente en la lista, manteniendo el orden
    void insertar(Paciente p) {
        Nodo* nuevo = new Nodo();
        nuevo->dato = p;
        nuevo->siguiente = nullptr;

        if (cabeza == nullptr || p.prioridad < cabeza->dato.prioridad) {
            nuevo->siguiente = cabeza; // El nuevo nodo apunta a la antigua cabeza
            cabeza = nuevo; // La nueva cabeza es el nuevo nodo
        } else {
            // Recorrer la lista para encontrar la posición correcta
            Nodo* actual = cabeza;
            while (actual->siguiente != nullptr && actual->siguiente->dato.prioridad <= p.prioridad) {
                // Avanzar mientras el siguiente tenga menor o igual prioridad
                actual = actual->siguiente;
            }
            // Insertar el nuevo nodo entre actual y actual->siguiente
            nuevo->siguiente = actual->siguiente;
            actual->siguiente = nuevo;
        }
    }

    // Función para extraer el paciente con mayor prioridad (la cabeza de la lista)
    Paciente extraerMax() {
        if (cabeza == nullptr) {
            cout << "Lista vacía." << endl;
            return {"", 0};
        }
        Paciente max = cabeza->dato; // El máximo es la cabeza
        Nodo* temp = cabeza; // Guardar el nodo a eliminar
        cabeza = cabeza->siguiente;
        delete temp;
        return max;
    }

    // Función para mostrar todos los pacientes
    void mostrar() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            actual->dato.mostrar();
            actual = actual->siguiente;
        }
    }
};

int main() {
    ListaOrdenada lista;
    lista.insertar({"Ana", 2});
    lista.insertar({"Juan", 1});
    lista.insertar({"Maria", 3});
    cout << "Lista Ordenada:" << endl;
    lista.mostrar();
    cout << "Atendiendo: ";
    lista.extraerMax().mostrar();
    return 0;
}
