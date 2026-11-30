#include <iostream>
#include <iomanip>
#include "mochila.h"
using namespace std;

int main() {
    const int N = 20;
    const long long FUERZA_BRUTA = 1LL << N;   // 2^20 subconjuntos

    // Instancia principal
    Mochila M = generarMochila(N, 2026);
    cout << "Instancia de " << N << " articulos (semilla 2026), capacidad " << M.capacidad
         << ", ordenados por valor/peso:\n";
    cout << left << setw(6) << "#" << setw(8) << "Peso" << setw(8) << "Valor" << "Razon\n";
    for (int i = 0; i < N; i++)
        cout << left << setw(6) << i << setw(8) << M.items[i].peso << setw(8) << M.items[i].valor
             << fixed << setprecision(2) << M.items[i].razon << "\n";

    ResMochila bb = branchAndBound(M);
    ResMochila bf = backtrackingSinCota(M);   // todos los subconjuntos

    cout << "\nValor optimo (Branch and Bound):          " << bb.mejor << "\n";
    cout << "Valor optimo (todos los subconjuntos):    " << bf.mejor << "  -> "
         << (bb.mejor == bf.mejor ? "coinciden" : "NO COINCIDEN") << "\n";
    cout << "Nodos explorados por Branch and Bound:    " << bb.nodos << "\n";
    cout << "Subconjuntos de la fuerza bruta (2^20):   " << FUERZA_BRUTA << "\n";
    cout << "Branch and Bound explora el " << setprecision(4) << 100.0 * bb.nodos / FUERZA_BRUTA
         << " % de 2^20 (" << setprecision(0) << (double)FUERZA_BRUTA / bb.nodos << " veces menos)\n";

    //Varias instancia la poda depende de los datos 
    cout << "\nOtras instancias de " << N << " articulos (semillas 1 a 10):\n";
    cout << left << setw(9) << "Semilla" << setw(12) << "Optimo" << setw(18) << "Nodos B&B"
         << "Nodos B&B / 2^20\n";
    cout << string(55, '-') << "\n";
    long long suma = 0, peor = 0;
    for (unsigned s = 1; s <= 10; s++) {
        Mochila Ms = generarMochila(N, s);
        ResMochila r = branchAndBound(Ms);
        suma += r.nodos;
        peor = max(peor, r.nodos);
        cout << left << setw(9) << s << setw(12) << r.mejor << setw(18) << r.nodos << fixed
             << setprecision(4) << 100.0 * r.nodos / FUERZA_BRUTA << " %\n";
    }
    cout << "\nPromedio de nodos: " << suma / 10 << " | peor caso observado: " << peor << "\n";
    return 0;
}