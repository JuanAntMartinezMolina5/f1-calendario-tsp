#include "grafo.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

bool verificarFloyd(const Matriz& C) {
    const std::size_t n = C.size();
    for (const auto& fila : C) {
        if (fila.size() != n) throw std::invalid_argument("Matriz no cuadrada");
        for (double km : fila) {
            if (!std::isfinite(km) || km < 0) throw std::invalid_argument("Distancia inválida");
        }
    }
    Matriz d = C;
    // Tras esta iteración, las escalas admisibles son los índices 0, ..., k.
    for (std::size_t k = 0; k < n; ++k) {
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (C[i][j] - d[i][j] > 1e-9) return false;
        }
    }
    return true;
}
