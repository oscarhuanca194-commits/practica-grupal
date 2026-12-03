#include <iostream>
#include <iomanip>
#include <vector>
#include <thread>
#include <mutex>
using namespace std;
const long long TOTAL_TERMINOS = 100000000;
const int NUM_HILOS = 4;
double suma_parcial_global = 0.0;
mutex mtx;
void calcularLeibniz(long long inicio, long long fin) {
    double suma_local = 0.0;
    for (long long k = inicio; k < fin; ++k) {
        double signo = (k % 2 == 0) ? 1.0 : -1.0;
        suma_local += signo / (2.0 * k + 1.0);
    }
    lock_guard<mutex> lock(mtx);
    suma_parcial_global += suma_local;
}
int main() {
    vector<thread> hilos;
    long long bloque = TOTAL_TERMINOS / NUM_HILOS;

    for (int i = 0; i < NUM_HILOS; ++i) {
        long long inicio = i * bloque;
        long long fin = (i == NUM_HILOS - 1) ? TOTAL_TERMINOS : (i + 1) * bloque;
        hilos.emplace_back(calcularLeibniz, inicio, fin);
    }
    for (auto& h : hilos) {
        h.join();
    }
    double pi_aproximado = 4.0 * suma_parcial_global;
    cout << fixed << setprecision(10);
    cout << "Valor aproximado de pi: " << pi_aproximado << endl;
    return 0;
}