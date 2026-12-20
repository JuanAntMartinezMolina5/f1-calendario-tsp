#include "grafo.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace {
using Mascara = std::uint64_t;
using Reloj = std::chrono::steady_clock;

Mascara bit(int i) {
    return Mascara{1} << i;
}

class Busqueda {
    const Matriz& C;
    const int fin;
    Resultado mejor{};
    std::vector<int> ruta;
    std::vector<std::vector<int>> vecinos;
    std::unordered_map<Mascara, double> arboles;
    // Un prefijo que llega más caro al mismo estado nunca mejora el resultado.
    std::vector<std::unordered_map<Mascara, double>> prefijos;

    double arbol(Mascara conjunto) {
        auto dato = arboles.find(conjunto);
        if (dato != arboles.end()) return dato->second;
        std::vector<int> nodos;
        for (int v = 0; v <= fin; ++v) {
            if (conjunto & bit(v)) nodos.push_back(v);
        }
        const double coste = costeMST(C, nodos);
        if (arboles.size() < 1000000) arboles.emplace(conjunto, coste);
        return coste;
    }

    bool descartable(int actual, Mascara pendientes, double acumulado) {
        // El resto de cualquier camino es un árbol que conecta estos vértices.
        const double limite = mejor.km - acumulado;
        if (arbol(pendientes | bit(actual) | bit(fin)) > limite + 1e-9) return true;

        // Al quitar ambos extremos queda un camino sobre los pendientes. Hay
        // que pagar también una conexión desde el actual y otra hacia la meta.
        double entrada = std::numeric_limits<double>::infinity();
        double salida = entrada;
        for (int i = 1; i < fin; ++i) {
            if (pendientes & bit(i)) {
                entrada = std::min(entrada, C[actual][i]);
                salida = std::min(salida, C[i][fin]);
            }
        }
        return arbol(pendientes) + entrada + salida > limite + 1e-9;
    }

    void buscar(int actual, Mascara pendientes, double acumulado) {
        if (acumulado >= mejor.km) return;
        if (!pendientes) {
            const double total = acumulado + C[actual][fin];
            if (total < mejor.km) {
                mejor.km = total;
                mejor.ruta = ruta;
                mejor.ruta.push_back(fin);
            }
            return;
        }
        // La sede y el conjunto pendiente determinan las continuaciones.
        auto& costes = prefijos[actual];
        auto previo = costes.find(pendientes);
        if (previo != costes.end()) {
            if (previo->second <= acumulado) return;
            previo->second = acumulado;
        } else if (costes.size() < 160000) {
            costes.emplace(pendientes, acumulado);
        }
        if (descartable(actual, pendientes, acumulado)) return;

        for (int v : vecinos[actual]) {
            if (!(pendientes & bit(v))) continue;
            const Mascara resto = pendientes ^ bit(v);
            ruta.push_back(v);
            buscar(v, resto, acumulado + C[actual][v]);
            ruta.pop_back();
        }
    }

public:
    explicit Busqueda(const Matriz& matriz)
        : C(matriz), fin(static_cast<int>(C.size()) - 1),
          vecinos(C.size()), prefijos(C.size()) {}

    Resultado resolver() {
        std::vector<int> oficial(C.size());
        std::iota(oficial.begin(), oficial.end(), 0);
        mejor.ruta = oficial;
        mejor.km = kmRuta(C, oficial);
        if (fin >= 2) {
            auto inicial = dosOpt(C, vecinoMasCercano(C).ruta);
            if (inicial.km < mejor.km) mejor = std::move(inicial);
            Mascara pendientes = 0;
            for (int v = 1; v < fin; ++v) pendientes |= bit(v);
            for (int u = 0; u < fin; ++u) {
                for (int v = 1; v < fin; ++v) {
                    if (u != v) vecinos[u].push_back(v);
                }
                std::stable_sort(vecinos[u].begin(), vecinos[u].end(),
                    [&](int a, int b) { return C[u][a] < C[u][b]; });
            }
            ruta.push_back(0);
            buscar(0, pendientes, 0.0);
        }
        return mejor;
    }
};
} // namespace

Resultado ramificacionPoda(const Matriz& C) {
    const auto inicio = Reloj::now();
    if (C.size() > 64) throw std::invalid_argument("La máscara de BB admite hasta 64 nodos");
    Resultado resultado = Busqueda(C).resolver();
    resultado.ms = std::chrono::duration<double, std::milli>(Reloj::now() - inicio).count();
    return resultado;
}
