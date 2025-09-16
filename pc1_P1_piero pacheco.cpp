#include <iostream>
using namespace std;

const int MAX = 100; 

void construirTriangulo(int niveles[][MAX], int n, int nivel) {
    if (n == 1) {
        return; 
    }
    for (int i = 0; i < n - 1; i++) {
        niveles[nivel + 1][i] = niveles[nivel][i] + niveles[nivel][i + 1];
    }
    construirTriangulo(niveles, n - 1, nivel + 1);
}
int sumaTotal(int niveles[][MAX], int nivel, int totalNiveles) {
    if (nivel == totalNiveles) {
        return 0;
    }
    int suma = 0;
    int tam = totalNiveles - nivel;
    for (int i = 0; i < tam; i++) {
        suma += niveles[nivel][i];
    }
    return suma + sumaTotal(niveles, nivel + 1, totalNiveles);
}
int maximoTriangulo(int niveles[][MAX], int nivel, int totalNiveles) {
    if (nivel == totalNiveles) {
        return niveles[0][0];
    }
    int maxActual = niveles[nivel][0];
    int tam = totalNiveles - nivel;
    for (int i = 1; i < tam; i++) {
        if (niveles[nivel][i] > maxActual) {
            maxActual = niveles[nivel][i];
        }
    }
    if (nivel + 1 == totalNiveles) {
        return maxActual;
    }
    int maxSiguiente = maximoTriangulo(niveles, nivel + 1, totalNiveles);
    return (maxActual > maxSiguiente) ? maxActual : maxSiguiente;
}

int main() {
    int arreglo[] = {-3, 1, 2, -4};
    int n = sizeof(arreglo) / sizeof(arreglo[0]);

    int niveles[MAX][MAX];
    for (int i = 0; i < n; i++) {
        niveles[0][i] = arreglo[i];
    }

    construirTriangulo(niveles, n, 0);

    cout << "Triangulo de sumas recursivas:" << endl;
    for (int nivel = 0; nivel < n; nivel++) {
        cout << "Nivel " << nivel << ": ";
        int tam = n - nivel;
        for (int i = 0; i < tam; i++) {
            cout << niveles[nivel][i] << " ";
        }
        cout << endl;
    }

    int suma = sumaTotal(niveles, 0, n);
    int maximo = maximoTriangulo(niveles, 0, n);

    cout << "Suma total de todos los niveles: " << suma << endl;
    cout << "Número máximo en el triángulo: " << maximo << endl;

    return 0;
}