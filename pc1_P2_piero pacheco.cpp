#include <iostream>
using namespace std;

const int MAX = 100;
bool esPerfecto(int num) {
    if (num <= 1) return false;
    int suma = 0;
    for (int i = 1; i <= num / 2; i++) {
        if (num % i == 0) {
            suma += i;
        }
    }
    return suma == num;
}
int buscarInferior(int arr[], int size, int X) {
    int indice = -1;
    for (int i = 0; i < size; i++) {
        if (arr[i] < X) {
            if (indice == -1 || arr[i] > arr[indice]) {
                indice = i;
            }
        }
    }
    return indice;
}

int main() {
    int N, M;
    cout << "Ingrese el limite inferior (N): ";
    cin >> N;
    cout << "Ingrese el limite superior (M): ";
    cin >> M;

    if (N > M) {
        cout << "El limite inferior debe ser menor o igual al limite superior." << endl;
        return 1;
    }

    int perfectos[MAX];
    int count = 0;
    for (int num = N; num <= M; num++) {
        if (esPerfecto(num)) {
            if (count < MAX) {
                perfectos[count] = num;
                count++;
            } else {
                cout << "Se alcanzo el limite maximo de numeros perfectos almacenados." << endl;
                break;
            }
        }
    }

    if (count == 0) {
        cout << "No se encontraron numeros perfectos en el rango dado." << endl;
    } else {
        cout << "Numeros perfectos encontrados: ";
        for (int i = 0; i < count; i++) {
            cout << perfectos[i];
            if (i != count - 1) cout << ", ";
        }
        cout << endl;
    }

    int X;
    cout << "Ingrese un numero: ";
    cin >> X;

    int idx = buscarInferior(perfectos, count, X);
    if (idx == -1) {
        cout << "No hay numero perfecto inferior a " << X << " en el rango dado." << endl;
    } else {
        cout << "Numero perfecto inferior mas cercano: " << perfectos[idx] << endl;
    }

    return 0;
}