#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <random>
#include <cmath>
using namespace std;
const int TOTAL_NUMEROS = 10000000;
const int NUM_HILOS = 4;
vector<int> numeros(TOTAL_NUMEROS);
long long total_primos = 0;
mutex mtx;
bool esPrimo(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}
void contarPrimosRango(int inicio, int fin) {
    for (int i = inicio; i < fin; ++i) {
        if (esPrimo(numeros[i])) {
            mtx.lock();
            total_primos++;
            mtx.unlock();
        }
    }
}
int main() {
    cout << "Generamos 10 millones de numeros aleatorios" << endl;
    mt19937 gen(42);
    uniform_int_distribution<int> dist(1, 100000);
    for (int i = 0; i < TOTAL_NUMEROS; ++i) {
        numeros[i] = dist(gen);
    }
    cout << "Calculamos la cantidad de numeros primos con " << NUM_HILOS << " hilos" << endl;
    vector<thread> hilos;
    int bloque = TOTAL_NUMEROS / NUM_HILOS;
    for (int i = 0; i < NUM_HILOS; ++i) {
        int inicio = i * bloque;
        int fin = (i == NUM_HILOS - 1) ? TOTAL_NUMEROS : (i + 1) * bloque;
        hilos.emplace_back(contarPrimosRango, inicio, fin);
    }
    for (auto& h : hilos) {
        h.join();
    }
    cout << "Cantidad total de numeros primos encontrados: " << total_primos << endl;
    return 0;
}