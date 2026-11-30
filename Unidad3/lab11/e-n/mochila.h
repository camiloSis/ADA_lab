// Compartido para ejercicios 3 y 4.
#pragma once
#include <vector>
#include <algorithm>
#include <random>
#include <functional>
using namespace std;

struct Item { int peso, valor; double razon; };

struct Mochila {
    vector<Item> items;   // ordenados por valor/peso decreciente (necesario para la cota)
    int capacidad = 0;
};

struct ResMochila {
    int mejor = 0;          // mejor valor encontrado
    long long nodos = 0;    // nodos explorados
};

// Arma la mochila y ordena los articulos por razon valor/peso, de mayor a menor
inline Mochila crearMochila(const vector<int> &pesos, const vector<int> &valores, int capacidad) {
    Mochila M;
    M.capacidad = capacidad;
    for (size_t i = 0; i < pesos.size(); i++)
        M.items.push_back({pesos[i], valores[i], (double)valores[i] / pesos[i]});
    sort(M.items.begin(), M.items.end(), [](const Item &a, const Item &b) { return a.razon > b.razon; });
    return M;
}

// Instancia aleatoria reproducible pesos en [1, 30], valores en [1, 60] y capacidad = mitad delpeso total
inline Mochila generarMochila(int n, unsigned semilla) {
    mt19937 rng(semilla);
    vector<int> pesos(n), valores(n);
    int total = 0;
    for (int i = 0; i < n; i++) {
        pesos[i] = 1 + rng() % 30;
        valores[i] = 1 + rng() % 60;
        total += pesos[i];
    }
    return crearMochila(pesos, valores, total / 2);
}

inline double cota(const Mochila &M, int i, int pesoActual, int valorActual) {
    if (pesoActual > M.capacidad) return 0;
    int n = (int)M.items.size();
    double b = valorActual;
    int restante = M.capacidad - pesoActual;
    int j = i;
    while (j < n && M.items[j].peso <= restante) {
        restante -= M.items[j].peso;
        b += M.items[j].valor;
        j++;
    }
    if (j < n) b += restante * M.items[j].razon;
    return b;
}

// Branch and Bound: ramifica (llevar / no llevar) y poda si la cota no supera el mejor valor.
inline ResMochila branchAndBound(const Mochila &M) {
    ResMochila R;
    int n = (int)M.items.size();
    function<void(int, int, int)> ramificar = [&](int i, int peso, int valor) {
        R.nodos++;
        if (peso > M.capacidad) return;                       // no cabe
        if (valor > R.mejor) R.mejor = valor;
        if (i == n) return;
        if (cota(M, i, peso, valor) <= R.mejor) return;       // poda por cota
        ramificar(i + 1, peso + M.items[i].peso, valor + M.items[i].valor);  // llevar
        ramificar(i + 1, peso, valor);                                       // no llevar
    };
    ramificar(0, 0, 0);
    return R;
}

inline ResMochila backtrackingSinCota(const Mochila &M, bool podarCapacidad = false) {
    ResMochila R;
    int n = (int)M.items.size();
    function<void(int, int, int)> explorar = [&](int i, int peso, int valor) {
        R.nodos++;
        if (podarCapacidad && peso > M.capacidad) return;
        if (i == n) {
            if (peso <= M.capacidad && valor > R.mejor) R.mejor = valor;
            return;
        }
        explorar(i + 1, peso + M.items[i].peso, valor + M.items[i].valor);
        explorar(i + 1, peso, valor);
    };
    explorar(0, 0, 0);
    return R;
}

// Los 12 articulos del ejercicio resuelto de la guia (capacidad 45): optimo 115, 61 nodos con B&B.
inline Mochila instanciaGuia12() {
    return crearMochila({12, 3, 2, 13, 6, 5, 5, 4, 13, 3, 12, 13},
                        {22, 7, 23, 18, 6, 5, 7, 11, 12, 21, 24, 5}, 45);
}