#include <iostream>
#include <vector>
using namespace std;

class Nodo {
public:
    int valor;
    Nodo(int v) : valor(v) {}
};

// Clase para la Cola de Prioridad con Heap Binario Máximo
class ColaPrioridad {
private:
    vector<Nodo> heap; // Vector de nodos que representa el heap

    // Función auxiliar para mantener la propiedad del heap hacia arriba (heapify up)
    // Esta función asegura que el heap siga siendo un Max-Heap después de insertar un elemento
    void heapificarArriba(int indice) {
        // Mientras no estemos en la raíz y el elemento actual sea mayor que su padre
        while (indice > 0) {
            int indicePadre = (indice - 1) / 2;
            if (heap[indice].valor > heap[indicePadre].valor) {
                swap(heap[indice], heap[indicePadre]);
                indice = indicePadre;
            } else {
                break;
            }
        }
    }

    // Función auxiliar para mantener la propiedad del heap hacia abajo (heapify down)
    // Esta función asegura que el heap siga siendo un Max-Heap después de extraer el máximo
    void heapificarAbajo(int indice) {
        int tamano = heap.size(); // Obtener el tamaño actual del heap
        while (true) {
            int indiceIzquierdo = 2 * indice + 1;
            int indiceDerecho = 2 * indice + 2;
            int indiceMayor = indice;

            // Verificar si el hijo izquierdo existe y es mayor
            if (indiceIzquierdo < tamano && heap[indiceIzquierdo].valor > heap[indiceMayor].valor) {
                indiceMayor = indiceIzquierdo;
            }
            // Verificar si el hijo derecho existe y es mayor
            if (indiceDerecho < tamano && heap[indiceDerecho].valor > heap[indiceMayor].valor) {
                indiceMayor = indiceDerecho;
            }
            // Si el mayor no es el actual, intercambiar y continuar
            if (indiceMayor != indice) {
                swap(heap[indice], heap[indiceMayor]);
                indice = indiceMayor;
            } else {
                break;
            }
        }
    }

public:
    // Función para insertar un elemento en el heap
    void insertar(int valor) {
        heap.push_back(Nodo(valor));
        heapificarArriba(heap.size() - 1);
    }

    // Función para extraer el elemento máximo (raíz del heap)
    int extraerMaximo() {
        if (heap.empty()) {
            cout << "Error: El heap está vacío." << endl;
            return -1;
        }
        int maximo = heap[0].valor; // El máximo es la raíz
        heap[0] = heap.back(); // Mover el último elemento a la raíz
        heap.pop_back();
        if (!heap.empty()) {
            heapificarAbajo(0);
        }
        return maximo;
    }

    // Función para mostrar el contenido del heap
    void mostrar() {
        if (heap.empty()) {
            cout << "El heap está vacío." << endl;
            return;
        }
        cout << "Contenido del heap: ";
        for (auto& nodo : heap) {
            cout << nodo.valor << " ";
        }
        cout << endl;
    }
};


int main() {
    ColaPrioridad cola;

    cola.insertar(10);
    cola.insertar(20);
    cola.insertar(5);
    cola.insertar(30);
    cola.insertar(15);

    cout << "Despues de insertar elementos:" << endl;
    cola.mostrar();


    cout << "Extraer maximo: " << cola.extraerMaximo() << endl;
    cola.mostrar();

    // Extraer otro máximo
    cout << "Extraer maximo: " << cola.extraerMaximo() << endl;
    cola.mostrar();

    return 0;
}

