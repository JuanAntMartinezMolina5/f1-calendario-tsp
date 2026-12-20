#include <algorithm>
#include <chrono>
#include <stdexcept>
#include "grafo.hpp"

// Fuerza bruta (modelo camino): prueba todos los órdenes posibles de los
// circuitos intermedios, con el 0 al principio y el n-1 al final.
// O((n-2)!): solo sirve para comprobar los métodos exactos con n pequeño.
Resultado fuerzaBruta(const Matriz& C) {
    const auto inicio = std::chrono::steady_clock::now();
    const int n = static_cast<int>(C.size());
    if (n > 12) {
        throw std::invalid_argument("fuerza bruta: demasiados circuitos (máximo 12)");
    }

    // Ruta inicial 0, 1, ..., n-1; next_permutation recorre las de los intermedios
    std::vector<int> ruta(n);
    for (int i = 0; i < n; ++i) {
        ruta[i] = i;
    }

    Resultado mejor{};
    mejor.ruta = ruta;
    mejor.km = kmRuta(C, ruta);

    if (n > 3) {
        while (std::next_permutation(ruta.begin() + 1, ruta.end() - 1)) {
            const double km = kmRuta(C, ruta);
            if (km < mejor.km) {
                mejor.km = km;
                mejor.ruta = ruta;
            }
        }
    }

    const auto fin = std::chrono::steady_clock::now();
    mejor.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    return mejor;
}
