#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>
#include <algorithm>
#include <functional>
using namespace std;

struct Resultado {
    bool existe = false;
    vector<int> subconjunto;
    long long nodos = 0;
};

Resultado subsetSum(vector<int> nums, int objetivo, bool podar) {
    sort(nums.rbegin(), nums.rend());   // de mayor a menor: la poda (1) y (2) actuan antes
    int n = (int)nums.size();

    // restante[i] = suma de nums[i..n-1], para la poda (2) en O(1)
    vector<int> restante(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) restante[i] = restante[i + 1] + nums[i];

    Resultado R;
    vector<int> actual;
    function<bool(int, int)> bt = [&](int i, int suma) -> bool {
        R.nodos++;
        if (suma == objetivo) { R.existe = true; R.subconjunto = actual; return true; }
        if (i == n) return false;
        if (podar) {
            if (suma > objetivo) return false;                   // poda (1)
            if (suma + restante[i] < objetivo) return false;     // poda (2)
        }
        actual.push_back(nums[i]);                               // tomar nums[i]
        if (bt(i + 1, suma + nums[i])) return true;
        actual.pop_back();
        return bt(i + 1, suma);                                  // no tomarlo
    };
    bt(0, 0);
    return R;
}

void caso(const vector<int> &nums, int objetivo) {
    Resultado sin = subsetSum(nums, objetivo, false);
    Resultado con = subsetSum(nums, objetivo, true);

    cout << "Objetivo " << objetivo << ": ";
    if (con.existe) {
        cout << "SI existe -> {";
        for (size_t i = 0; i < con.subconjunto.size(); i++)
            cout << (i ? ", " : "") << con.subconjunto[i];
        cout << "}\n";
    } else {
        cout << "NO existe ningun subconjunto\n";
    }
    cout << "  Sin poda: " << setw(6) << sin.nodos << " nodos | Con poda: " << setw(6) << con.nodos
         << " nodos | 2^n = " << (1LL << nums.size()) << "\n";
    if (sin.existe != con.existe) cout << "  ERROR: las dos versiones discrepan\n";
}

int main() {
    // Conjunto de ejemplo
    vector<int> nums = {7, 12, 5, 21, 9, 14, 3, 18, 25, 6, 11, 16};
    cout << "Conjunto (" << nums.size() << " numeros): ";
    for (int x : nums) cout << x << " ";
    cout << "| suma total = " << accumulate(nums.begin(), nums.end(), 0) << "\n\n";

    caso(nums, 40);     // existe
    caso(nums, 100);    // existe
    caso(nums, 600);    // mayor que la suma total: la poda (2) lo descarta en la raiz

    // Caso en que NO existe y hay que explorar mucho: todos pares y objetivo impar.
    vector<int> pares = {8, 12, 6, 20, 14, 10, 16, 22, 18, 24, 4, 26};
    cout << "\nConjunto de numeros PARES: ";
    for (int x : pares) cout << x << " ";
    cout << "\n\n";
    caso(pares, 55);    // impar: imposible
    return 0;
}