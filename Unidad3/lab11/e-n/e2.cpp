#include <iostream>
#include <iomanip>
#include "nreinas.h"
using namespace std;

int main() {
    const int N = 8;

    ResultadoReinas primera = resolverNReinas(N, true);    // se detiene al encontrar la primera
    ResultadoReinas todas = resolverNReinas(N, false);     // cuenta las 92

    cout << "Primera solucion de " << N << "-Reinas (fila -> columna):\n  ";
    for (int f = 0; f < N; f++) cout << "(" << f << "," << primera.primera[f] << ") ";
    cout << "\n\n";

    for (int f = 0; f < N; f++) {
        cout << "  ";
        for (int c = 0; c < N; c++) cout << (primera.primera[f] == c ? "R " : ". ");
        cout << "\n";
    }

    cout << "\n" << left << setw(28) << "" << setw(12) << "Soluciones" << setw(10) << "Nodos"
         << "Revisiones\n";
    cout << string(60, '-') << "\n";
    cout << left << setw(28) << "Solo la primera" << setw(12) << primera.soluciones
         << setw(10) << primera.nodos << primera.revisiones << "\n";
    cout << left << setw(28) << "Contar todas" << setw(12) << todas.soluciones
         << setw(10) << todas.nodos << todas.revisiones << "\n";
    cout << "\nLa primera solucion se alcanza con el " << fixed << setprecision(2)
         << 100.0 * primera.nodos / todas.nodos << " % de los nodos del recorrido completo ("
         << (double)todas.nodos / primera.nodos << " veces menos).\n";
    return 0;
}