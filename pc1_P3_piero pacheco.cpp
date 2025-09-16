#include <iostream>

using namespace std;
int contarFrecuencia(int arr[], int n, int valor) {
    int contador = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == valor) contador++;
    }
    return contador;
}
bool existe(int arr[], int n, int valor) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == valor) return true;
    }
    return false;
}
void copiar(int origen[], int destino[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origen[i];
    }
}
void merge(int arr[], int izq[], int nIzq, int der[], int nDer) {
    int i = 0, j = 0, k = 0;

    while (i < nIzq && j < nDer) {
        if (izq[i] < der[j]) {
            arr[k++] = izq[i++];
        } else {
            arr[k++] = der[j++];
        }
    }

    while (i < nIzq) arr[k++] = izq[i++];
    while (j < nDer) arr[k++] = der[j++];
}

void mergeSort(int arr[], int n) {
    if (n <= 1) return;

    int mitad = n / 2;
    int izq[100], der[100];

    for (int i = 0; i < mitad; i++) izq[i] = arr[i];
    for (int i = mitad; i < n; i++) der[i - mitad] = arr[i];

    mergeSort(izq, mitad);
    mergeSort(der, n - mitad);
    merge(arr, izq, mitad, der, n - mitad);
}

void ordenarPorFrecuencia(int arr[], int n, int resultado[]) {
    int unicos[100];
    int nUnicos = 0;
    for (int i = 0; i < n; i++) {
        if (!existe(unicos, nUnicos, arr[i])) {
            unicos[nUnicos++] = arr[i];
        }
    }
    for (int i = 0; i < nUnicos - 1; i++) {
        for (int j = 0; j < nUnicos - i - 1; j++) {
            int f1 = contarFrecuencia(arr, n, unicos[j]);
            int f2 = contarFrecuencia(arr, n, unicos[j + 1]);
            if (f1 < f2 || (f1 == f2 && unicos[j] > unicos[j + 1])) {
                int temp = unicos[j];
                unicos[j] = unicos[j + 1];
                unicos[j + 1] = temp;
            }
        }
    }
    int k = 0;
    for (int i = 0; i < nUnicos; i++) {
        int freq = contarFrecuencia(arr, n, unicos[i]);
        for (int j = 0; j < freq; j++) {
            resultado[k++] = unicos[i];
        }
    }
}
int main() {
    int arr[100] = {4, 1, 2, 2, 3, 4, 4, 1};
    int n = 8;
    mergeSort(arr, n);
    cout << "Ordenado: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
    int resultado[100];
    ordenarPorFrecuencia(arr, n, resultado);

    cout << "Reordenado por frecuencia: ";
    for (int i = 0; i < n; i++) cout << resultado[i] << " ";
    cout << endl;

    return 0;
}