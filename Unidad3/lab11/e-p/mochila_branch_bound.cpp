#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item { int peso, valor; double razon; };

int n, capacidad;
vector<Item> items;
int mejor = 0;

double cota(int i, int pesoActual, int valorActual) {
    if (pesoActual > capacidad) return 0;
    double b = valorActual;
    int pesoRestante = capacidad - pesoActual;
    int j = i;
    while (j < n && items[j].peso <= pesoRestante) {
        pesoRestante -= items[j].peso;
        b += items[j].valor;
        j++;
    }
    if (j < n) b += pesoRestante * items[j].razon;
    return b;
}

void ramificar(int i, int pesoActual, int valorActual) {
    if (pesoActual > capacidad) return;
    if (valorActual > mejor) mejor = valorActual;
    if (i == n) return;
    if (cota(i, pesoActual, valorActual) <= mejor) return;   // poda

    ramificar(i + 1, pesoActual + items[i].peso, valorActual + items[i].valor); // incluir
    ramificar(i + 1, pesoActual, valorActual);                                  // excluir
}

int main() {
    vector<int> pesos   = { 12, 3, 2, 13, 6, 5, 5, 4, 13, 3, 12, 13 };
    vector<int> valores = { 22, 7, 23, 18, 6, 5, 7, 11, 12, 21, 24, 5 };
    n = pesos.size();
    capacidad = 45;

    for (int i = 0; i < n; i++)
        items.push_back({ pesos[i], valores[i], (double)valores[i] / pesos[i] });
    sort(items.begin(), items.end(), [](Item a, Item b) { return a.razon > b.razon; });

    ramificar(0, 0, 0);
    cout << "Valor optimo (Branch and Bound): " << mejor << endl;
    return 0;
}
