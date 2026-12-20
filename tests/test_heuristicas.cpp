#include <algorithm>
#include <cstdio>
#include <numeric>
#include "grafo.hpp"

// Comprueba que una ruta empieza en 0, acaba en n-1 y pasa una vez por cada circuito.
static bool rutaValida(const std::vector<int>& ruta, int n) {
    std::vector<int> ordenada = ruta;
    std::sort(ordenada.begin(), ordenada.end());
    std::vector<int> esperada(n);
    std::iota(esperada.begin(), esperada.end(), 0);
    return ordenada == esperada && ruta.front() == 0 && ruta.back() == n - 1;
}

int main() {
    const auto plan = leerCalendario("data/calendarios/2026_planificado.csv");
    const Matriz C = matrizCostes(plan);
    const int n = static_cast<int>(plan.size());

    const Resultado nn = vecinoMasCercano(C);
    std::printf("vecino más cercano: %.1f km (esperado 64328.8), ruta válida: %s\n",
                nn.km, rutaValida(nn.ruta, n) ? "sí" : "NO");

    const Resultado dos = dosOpt(C, nn.ruta);
    std::printf("2-opt desde el vecino más cercano: %.1f km (esperado 59071.2), ruta válida: %s\n",
                dos.km, rutaValida(dos.ruta, n) ? "sí" : "NO");
    std::printf("óptimo (54693) <= 2-opt <= vecino más cercano: %s\n",
                (54693.0 <= dos.km && dos.km <= nn.km) ? "sí" : "NO");

    std::vector<int> oficial(n);
    std::iota(oficial.begin(), oficial.end(), 0);
    const Resultado dosOficial = dosOpt(C, oficial);
    std::printf("2-opt desde el orden oficial: %.1f km (esperado 58660.4), ruta válida: %s\n",
                dosOficial.km, rutaValida(dosOficial.ruta, n) ? "sí" : "NO");
    return 0;
}
