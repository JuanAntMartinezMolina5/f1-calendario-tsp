#include <cstdio>
#include <numeric>
#include "grafo.hpp"

// Comprueba costeMST con los calendarios de prueba y planificado.
int main() {
    const auto prueba = leerCalendario("data/calendarios/prueba.csv");
    const Matriz C1 = matrizCostes(prueba);
    std::vector<int> todos1(prueba.size());
    std::iota(todos1.begin(), todos1.end(), 0);
    std::printf("prueba.csv, 4 circuitos: %.1f km (esperado 21780.5)\n", costeMST(C1, todos1));

    const auto plan = leerCalendario("data/calendarios/2026_planificado.csv");
    const Matriz C2 = matrizCostes(plan);
    std::vector<int> todos2(plan.size());
    std::iota(todos2.begin(), todos2.end(), 0);
    std::printf("planificado, 24 circuitos: %.1f km (esperado 45055.7)\n", costeMST(C2, todos2));
    std::printf("planificado, 4 primeros: %.1f km (esperado 16361.1)\n", costeMST(C2, {0, 1, 2, 3}));
    std::printf("un solo nodo: %.1f km (esperado 0.0)\n", costeMST(C2, {5}));
    std::printf("cota <= orden oficial: %s\n",
                costeMST(C2, todos2) <= kmRuta(C2, todos2) ? "sí" : "NO");
    return 0;
}
