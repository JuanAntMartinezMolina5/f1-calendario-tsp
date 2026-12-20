#include "comun.hpp"

int main() {
    std::cout << "Held-Karp\n";
    casosPequenos(heldKarp);
    calendariosGrandes(heldKarp);
    bool rechazado = false;
    try {
        heldKarp(Matriz(26, std::vector<double>(26)));
    } catch (const std::invalid_argument&) {
        rechazado = true;
    }
    exigir(rechazado, "límite de 25 circuitos");
    const Matriz casiEmpate{{0,1.00000001,1,2},{1.00000001,0,1,1},{1,1,0,1},{2,1,1,0}};
    exigir(heldKarp(casiEmpate).km == 3, "resolver el empate aparente en float");
    std::cout << "Límite de memoria y rutas casi idénticas: OK\n";
}
