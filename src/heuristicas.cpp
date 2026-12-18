#include <algorithm>
#include <chrono>
#include "grafo.hpp"

// Vecino más cercano (modelo camino): sale del circuito 0, va siempre al
// circuito pendiente más cercano y termina en el último (n-1). O(n^2).
Resultado vecinoMasCercano(const Matriz& C) {
    const auto inicio = std::chrono::steady_clock::now();
    const int n = static_cast<int>(C.size());
    Resultado r{};

    if (n > 0) {
        std::vector<bool> visitado(n, false);
        visitado[0] = true;
        visitado[n - 1] = true;  // el último circuito se reserva para el final
        r.ruta.push_back(0);
        int actual = 0;

        for (int paso = 1; paso < n - 1; ++paso) {
            int siguiente = -1;
            for (int j = 1; j < n - 1; ++j) {
                if (!visitado[j] && (siguiente == -1 || C[actual][j] < C[actual][siguiente])) {
                    siguiente = j;
                }
            }
            visitado[siguiente] = true;
            r.ruta.push_back(siguiente);
            actual = siguiente;
        }

        if (n > 1) {
            r.ruta.push_back(n - 1);
        }
    }

    r.km = kmRuta(C, r.ruta);
    const auto fin = std::chrono::steady_clock::now();
    r.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    return r;
}

// 2-opt (modelo camino): mientras haya mejora, invierte el tramo ruta[i..j]
// si así la ruta se acorta. Las posiciones 0 y n-1 (los extremos) no se mueven.
Resultado dosOpt(const Matriz& C, std::vector<int> ruta) {
    const auto inicio = std::chrono::steady_clock::now();
    const int n = static_cast<int>(ruta.size());
    bool mejora = true;

    while (mejora) {
        mejora = false;
        for (int i = 1; i < n - 2; ++i) {
            for (int j = i + 1; j < n - 1; ++j) {
                // Al invertir ruta[i..j] solo cambian dos aristas (la matriz es simétrica):
                // (ruta[i-1], ruta[i]) y (ruta[j], ruta[j+1]) pasan a ser
                // (ruta[i-1], ruta[j]) y (ruta[i], ruta[j+1]).
                const double antes = C[ruta[i - 1]][ruta[i]] + C[ruta[j]][ruta[j + 1]];
                const double despues = C[ruta[i - 1]][ruta[j]] + C[ruta[i]][ruta[j + 1]];
                if (despues < antes - 1e-9) {
                    std::reverse(ruta.begin() + i, ruta.begin() + j + 1);
                    mejora = true;
                }
            }
        }
    }

    Resultado r{};
    r.ruta = ruta;
    r.km = kmRuta(C, ruta);
    const auto fin = std::chrono::steady_clock::now();
    r.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    return r;
}
