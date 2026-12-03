#include "grafo.hpp"

#include <chrono>
#include <numeric>

namespace {

void buscar(const Matriz& C, std::vector<int>& ruta,
            std::vector<bool>& visitado, double acumulado, Resultado& mejor) {
    if (acumulado >= mejor.km) {
        return;
    }

    const int ultimo = static_cast<int>(C.size()) - 1;
    const int actual = ruta.back();

    if (ruta.size() == C.size() - 1) {
        const double total = acumulado + C[actual][ultimo];
        if (total < mejor.km) {
            mejor.km = total;
            mejor.ruta = ruta;
            mejor.ruta.push_back(ultimo);
        }
        return;
    }

    for (int siguiente = 1; siguiente < ultimo; ++siguiente) {
        if (visitado[siguiente]) {
            continue;
        }

        visitado[siguiente] = true;
        ruta.push_back(siguiente);
        buscar(C, ruta, visitado, acumulado + C[actual][siguiente], mejor);
        ruta.pop_back();
        visitado[siguiente] = false;
    }
}

}  // namespace

Resultado ramificacionPoda(const Matriz& C) {
    const auto inicio = std::chrono::steady_clock::now();

    Resultado mejor{};
    mejor.ruta.resize(C.size());
    std::iota(mejor.ruta.begin(), mejor.ruta.end(), 0);
    mejor.km = kmRuta(C, mejor.ruta);

    if (C.size() > 2) {
        std::vector<int> ruta{0};
        std::vector<bool> visitado(C.size(), false);
        visitado[0] = true;
        buscar(C, ruta, visitado, 0.0, mejor);
    }

    const auto fin = std::chrono::steady_clock::now();
    mejor.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    return mejor;
}
