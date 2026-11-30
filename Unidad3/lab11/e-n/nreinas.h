// compartido para los ejercicios 1 y 2.

#pragma once
#include <vector>
#include <cstdlib>
#include <functional>
using namespace std;

struct ResultadoReinas {
    long long soluciones = 0;
    long long nodos = 0;
    long long revisiones = 0;
    vector<int> primera;   // primera solucion encontrada: primera[fila] = columna
};

// soloPrimera = false -> recorre todo el arbol y cuenta todas las soluciones
// soloPrimera = true  -> se detiene en cuanto encuentra la primera solucion
inline ResultadoReinas resolverNReinas(int n, bool soloPrimera = false) {
    ResultadoReinas R;
    vector<int> col(n, -1);   // col[fila] = columna de la reina de esa fila
    R.nodos = 1;              // el tablero vacio cuenta como nodo
    bool parar = false;

    // (Por construccion hay una sola reina por fila, asi que las filas no se revisan)
    auto esSegura = [&](int fila, int c) {
        R.revisiones++;
        for (int f = 0; f < fila; f++)
            if (col[f] == c || abs(col[f] - c) == abs(f - fila)) return false;
        return true;
    };

    function<void(int)> backtrack = [&](int fila) {
        if (fila == n) {
            R.soluciones++;
            if (R.primera.empty()) R.primera = col;
            if (soloPrimera) parar = true;
            return;
        }
        for (int c = 0; c < n && !parar; c++) {
            if (esSegura(fila, c)) {   // poda: las casillas atacadas ni se exploran
                col[fila] = c;
                R.nodos++;
                backtrack(fila + 1);
            }   
        }
    };

    backtrack(0);
    return R;
}