#include <iostream>
#include <iomanip>
#include <chrono>
#include "mochila.h"
using namespace std;
using Reloj = chrono::steady_clock;

template <class F>
double microsegundos(F f, int reps) {
    volatile int sumidero = 0;
    auto t0 = Reloj::now();
    for (int i = 0; i < reps; i++) sumidero = sumidero + f().mejor;
    double us = chrono::duration<double, micro>(Reloj::now() - t0).count() / reps;
    (void)sumidero;
    return us;
}

int main() {
    Mochila M = instanciaGuia12();
    cout << "Instancia de la guia: 12 articulos, capacidad " << M.capacidad << "\n\n";

    ResMochila bb = branchAndBound(M);
    ResMochila sin = backtrackingSinCota(M);                  // todos los subconjuntos
    ResMochila fact = backtrackingSinCota(M, true);           // extra: solo poda por capacidad

    double tBB = microsegundos([&] { return branchAndBound(M); }, 200000);
    double tSin = microsegundos([&] { return backtrackingSinCota(M); }, 20000);
    double tFact = microsegundos([&] { return backtrackingSinCota(M, true); }, 20000);

    cout << left << setw(42) << "Metodo" << setw(9) << "Optimo" << setw(10) << "Nodos"
         << setw(16) << "Tiempo (us)" << "Veces mas lento que B&B\n";
    cout << string(92, '-') << "\n";
    auto fila = [&](const string &n, const ResMochila &r, double t) {
        cout << left << setw(42) << n << setw(9) << r.mejor << setw(10) << r.nodos << fixed
             << setw(16) << setprecision(3) << t << setprecision(1) << t / tBB << "x\n";
    };
    fila("Branch and Bound (con cota)", bb, tBB);
    fila("Backtracking sin cota (2^12 subconj.)", sin, tSin);
    fila("Backtracking sin cota + poda capacidad", fact, tFact);

    cout << "\nNodos: B&B explora " << bb.nodos << " de los " << sin.nodos << " que visita el backtracking sin cota ("
         << setprecision(1) << (double)sin.nodos / bb.nodos << " veces menos).\n";
    return 0;
}