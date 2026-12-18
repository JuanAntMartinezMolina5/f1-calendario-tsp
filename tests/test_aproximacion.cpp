#include <algorithm>
#include <cstdio>
#include <numeric>
#include "grafo.hpp"

// Comprueba la aproximación por árbol con el calendario planificado.
int main() {
    const auto plan = leerCalendario("data/calendarios/2026_planificado.csv");
    const Matriz C = matrizCostes(plan);
    const int n = static_cast<int>(plan.size());

    const Resultado r = aproximacionArbol(C);
    std::vector<int> ordenada = r.ruta;
    std::sort(ordenada.begin(), ordenada.end());
    std::vector<int> esperada(n);
    std::iota(esperada.begin(), esperada.end(), 0);
    const bool valida = ordenada == esperada && r.ruta.front() == 0 && r.ruta.back() == n - 1;

    std::vector<int> todos(n);
    std::iota(todos.begin(), todos.end(), 0);
    const double cota = 2.0 * costeMST(C, todos) + C[0][n - 1];

    std::printf("aproximación por árbol: %.1f km (esperado 64321.9), ruta válida: %s\n",
                r.km, valida ? "sí" : "NO");
    std::printf("óptimo (54693) <= aproximación <= 2*MST + C[0][n-1] (%.1f): %s\n",
                cota, (54693.0 <= r.km && r.km <= cota) ? "sí" : "NO");
    std::printf("prueba.csv: %.1f km (esperado 21780.5)\n",
                aproximacionArbol(matrizCostes(leerCalendario("data/calendarios/prueba.csv"))).km);
    return 0;
}
