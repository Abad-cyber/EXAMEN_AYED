#include <iostream>
#include <vector>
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

// Clase para la Cola de Prioridad con Heap Binario
class ColaPrioridadHeap {
private:
    vector<Paciente> heap;

public:
    // Función para insertar un paciente en el heap
    void insertar(Paciente p) {
        heap.push_back(p); // Agregar el paciente al final del vector
        int indice = heap.size() - 1; // Índice del nuevo elemento
        // Bucle para subir el elemento hacia la raíz si tiene mayor prioridad (menor número)
        while (indice > 0) {
            int padre = (indice - 1) / 2;
            if (heap[indice].prioridad < heap[padre].prioridad) { // Si el hijo tiene mayor prioridad
                swap(heap[indice], heap[padre]);
                indice = padre; // Moverse al padre para continuar verificando
            } else {
                break;
            }
        }
    }

    // Función para extraer el paciente con mayor prioridad (la raíz del heap)
    Paciente extraerMax() {
        if (heap.empty()) {
            cout << "Cola vacía." << endl;
            return {"", 0};
        }
        Paciente max = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        // Bajar el elemento desde la raíz para mantener la propiedad del heap
        int indice = 0;
        int n = heap.size();
        while (true) {
            int izquierdo = 2 * indice + 1; // Índice del hijo izquierdo
            int derecho = 2 * indice + 2; // Índice del hijo derecho
            int menor = indice; // Asumir que el menor es el actual
            if (izquierdo < n && heap[izquierdo].prioridad < heap[menor].prioridad) {
                menor = izquierdo; // El hijo izquierdo tiene mayor prioridad
            }
            if (derecho < n && heap[derecho].prioridad < heap[menor].prioridad) {
                menor = derecho; // El hijo derecho tiene mayor prioridad
            }
            if (menor != indice) { // Si hay un hijo con mayor prioridad
                swap(heap[indice], heap[menor]); // Intercambiar
                indice = menor; // Moverse al hijo
            } else {
                break;
            }
        }
        return max;
    }

    // Función para mostrar todos los pacientes

    void mostrar() {
        for (auto& p : heap) {
            p.mostrar();
        }
    }
};

int main() {
    ColaPrioridadHeap cola;
    cola.insertar({"Ana", 2});
    cola.insertar({"Juan", 1});
    cola.insertar({"Maria", 3});
    cout << "Cola con Heap:" << endl;
    cola.mostrar();
    cout << "Atendiendo: ";
    cola.extraerMax().mostrar();
    return 0;
}
