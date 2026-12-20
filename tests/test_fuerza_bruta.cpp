#include <cstdio>
#include <utility>
#include "grafo.hpp"

// Comprueba la fuerza bruta con calendarios pequeños de resultado conocido.
int main() {
    const auto prueba = leerCalendario("data/calendarios/prueba.csv");
    std::printf("prueba.csv: %.1f km (esperado 21780.5)\n", fuerzaBruta(matrizCostes(prueba)).km);

    const auto plan = leerCalendario("data/calendarios/2026_planificado.csv");
    const std::pair<int, double> casos[] = {{6, 29276.4}, {8, 37652.0}, {10, 38147.6}};
    for (const auto& [n, esperado] : casos) {
        const std::vector<Circuito> primeros(plan.begin(), plan.begin() + n);
        const Resultado r = fuerzaBruta(matrizCostes(primeros));
        std::printf("planificado, %d primeros circuitos: %.1f km (esperado %.1f)\n", n, r.km, esperado);
    }
    return 0;
}
