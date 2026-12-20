#include "grafo.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace {
using Mascara = std::uint32_t;
using Reloj = std::chrono::steady_clock;

// Fila S: se almacenan solo los j de S, por orden de bit. El bit j corresponde
// al circuito j+1. Los extremos fijos nunca ocupan bits.
class Tabla {
    std::vector<std::uint32_t> inicio;
    std::vector<std::uint8_t> cantidad;
    std::vector<std::uint8_t> primero;
    std::vector<float> coste;
    std::vector<std::uint8_t> anterior;
    const Matriz& C;
    const int m;
    const Mascara total;

    static Mascara bit(int j) { return Mascara{1} << j; }

    std::size_t indice(Mascara s, int j) const {
        return inicio[s] + cantidad[s & (bit(j) - 1)];
    }

    // En un empate por redondeo de la tabla float se reconstruye el prefijo
    // elegido y se vuelve a sumar con los double originales, en orden de ruta.
    double prefijo(Mascara s, int j) const {
        if (s == bit(j)) return C[0][j + 1];
        const int i = anterior[indice(s, j)];
        return prefijo(s ^ bit(j), i) + C[i + 1][j + 1];
    }

    void calcular(Mascara s, int j, std::size_t celda) {
        const Mascara resto = s ^ bit(j);
        if (!resto) {
            coste[celda] = static_cast<float>(C[0][j + 1]);
            return;
        }
        // El error puede acumularse hasta una vez por tramo. Recalcular las
        // alternativas cercanas evita decidir una ruta por el redondeo a float.
        constexpr double margen = 64.0 * std::numeric_limits<float>::epsilon();
        double minimo = std::numeric_limits<double>::infinity();
        int padre = -1;
        std::size_t p = inicio[resto];
        for (Mascara t = resto; t; t &= t - 1, ++p) {
            const int i = primero[t];
            double candidato = coste[p] + C[i + 1][j + 1];
            if (padre >= 0 && std::abs(candidato - minimo) <= margen * minimo) {
                candidato = prefijo(resto, i) + C[i + 1][j + 1];
                minimo = prefijo(resto, padre) + C[padre + 1][j + 1];
            }
            if (candidato < minimo) {
                minimo = candidato;
                padre = i;
            }
        }
        coste[celda] = static_cast<float>(minimo);
        anterior[celda] = static_cast<std::uint8_t>(padre);
    }

public:
    explicit Tabla(const Matriz& matriz)
        : C(matriz), m(static_cast<int>(C.size()) - 2), total(bit(m) - 1) {
        inicio.resize(total + 2);
        cantidad.resize(total + 1);
        primero.resize(total + 1);
        for (Mascara s = 1; s <= total; ++s) {
            cantidad[s] = cantidad[s >> 1] + (s & 1);
            primero[s] = (s & 1) ? 0 : 1 + primero[s >> 1];
            inicio[s + 1] = inicio[s] + cantidad[s];
        }
        coste.resize(inicio.back());
        anterior.resize(inicio.back());
    }

    std::vector<int> resolver() {
        for (Mascara s = 1; s <= total; ++s) {
            std::size_t celda = inicio[s];
            for (Mascara t = s; t; t &= t - 1) calcular(s, primero[t], celda++);
        }
        double minimo = std::numeric_limits<double>::infinity();
        int ultimo = -1;
        for (int j = 0; j < m; ++j) {
            const double km = prefijo(total, j) + C[j + 1].back();
            if (km < minimo) {
                minimo = km;
                ultimo = j;
            }
        }
        std::vector<int> ruta(C.size());
        ruta.back() = m + 1;
        Mascara s = total;
        for (int lugar = m; lugar > 0; --lugar) {
            ruta[lugar] = ultimo + 1;
            const int padre = anterior[indice(s, ultimo)];
            s ^= bit(ultimo);
            ultimo = padre;
        }
        return ruta;
    }
};
} // namespace

Resultado heldKarp(const Matriz& C) {
    const auto inicio = Reloj::now();
    if (C.size() > 25) throw std::invalid_argument("Held-Karp admite hasta 25 circuitos");
    Resultado r{};
    if (C.size() < 3) {
        r.ruta.resize(C.size());
        std::iota(r.ruta.begin(), r.ruta.end(), 0);
    } else {
        r.ruta = Tabla(C).resolver();
    }
    r.km = kmRuta(C, r.ruta);
    r.ms = std::chrono::duration<double, std::milli>(Reloj::now() - inicio).count();
    return r;
}
