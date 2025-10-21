#include <iostream>
#include <vector>
using namespace std;

// Función para obtener el dígito en la posición 'exp' (unidad, decena, centena, etc.)
int obtenerDigito(int num, int exp) {
    return (num / exp) % 10;
}

// Función para realizar el ordenamiento por conteo basado en el dígito actual
void ordenamientoPorConteo(vector<int>& arr, int exp) {
    int n = arr.size();
    vector<int> salida(n); // Array de salida para almacenar los números ordenados
    vector<int> conteo(10, 0); // Array de conteo para los dígitos (0-9)

    // Contar ocurrencias de cada dígito en la posición actual
    for (int i = 0; i < n; i++) {
        int digito = obtenerDigito(arr[i], exp);
        conteo[digito]++;
    }

    // Modificar el array de conteo para que contenga las posiciones reales en el array de salida
    for (int i = 1; i < 10; i++) {
        conteo[i] += conteo[i - 1];
    }

    // Construir el array de salida en orden
    for (int i = n - 1; i >= 0; i--) {
        int digito = obtenerDigito(arr[i], exp);
        salida[conteo[digito] - 1] = arr[i];
        conteo[digito]--;
    }

    // Copiar el array de salida a arr, para que arr contenga los números ordenados
    for (int i = 0; i < n; i++) {
        arr[i] = salida[i];
    }
}

// Función principal de Radix Sort
void radixSort(vector<int>& arr) {
    // Encontrar el número máximo para determinar cuántos dígitos tiene
    int maxNum = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > maxNum) {
            maxNum = arr[i]; // Actualizar el máximo si se encuentra un número mayor
        }
    }

    // Aplicar el ordenamiento por conteo para cada dígito
    for (int exp = 1; maxNum / exp > 0; exp *= 10) {
        ordenamientoPorConteo(arr, exp); // Ordenar por el dígito actual
    }
}

void imprimirArray(const vector<int>& arr) {
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;
}


int main() {
    vector<int> arr = {329, 457, 657, 839, 436, 720, 355};

    cout << "Array original: ";
    imprimirArray(arr);

    radixSort(arr);

    cout << "Array ordenado: ";
    imprimirArray(arr);
    return 0;
}

