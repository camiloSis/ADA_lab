#include <iostream>
#include <iomanip>
#include <cmath>
#include "nreinas.h"
using namespace std;

int main() {
    cout << "N-Reinas con backtracking (nodo = colocacion valida, incluido el tablero vacio)\n\n";
    cout << left << setw(5) << "n" << setw(13) << "Soluciones" << setw(16) << "Nodos"
         << setw(17) << "Revisiones" << setw(18) << "Combinaciones n^n" << "Nodos(n)/Nodos(n-1)\n";
    cout << string(86, '-') << "\n";

    long long previo = 0;
    for (int n = 4; n <= 10; n++) {
        ResultadoReinas r = resolverNReinas(n);
        cout << left << setw(5) << n << setw(13) << r.soluciones << setw(16) << r.nodos
             << setw(17) << r.revisiones << setw(18) << fixed << setprecision(0) << pow(n, n);
        if (previo) cout << setprecision(2) << (double)r.nodos / previo << "x";
        else cout << "-";
        cout << "\n";
        previo = r.nodos;
    }

    cout << "\nLos dos casos pedidos:\n";
    for (int n : {6, 10}) {
        ResultadoReinas r = resolverNReinas(n);
        cout << "  n = " << setw(2) << n << ": " << r.soluciones << " soluciones, " << r.nodos
             << " nodos explorados\n";
    }
    return 0;
}