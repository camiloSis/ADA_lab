#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int n;
vector<int> col;      // col[fila] = columna donde esta la reina
int soluciones = 0;

bool esSegura(int fila, int columna) {
    for (int f = 0; f < fila; f++) {
        if (col[f] == columna) return false;
        if (abs(col[f] - columna) == abs(f - fila)) return false;
    }
    return true;
}

void backtrack(int fila) {
    if (fila == n) {
        soluciones++;
        return;
    }
    for (int c = 0; c < n; c++) {
        if (esSegura(fila, c)) {
            col[fila] = c;
            backtrack(fila + 1);
        }
    }
}

int main() {
    n = 8;
    col.assign(n, -1);
    backtrack(0);
    cout << "Soluciones para " << n << "-Reinas: " << soluciones << endl;
    return 0;
}
