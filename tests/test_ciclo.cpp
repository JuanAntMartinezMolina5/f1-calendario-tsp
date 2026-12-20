#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numeric>
#include <random>
#include <string>
#include "grafo.hpp"

// Comprueba el modelo ciclo (matrizCiclo + los algoritmos del modelo camino).

// Fuerza bruta de ciclos, sin matrizCiclo: el 0 fijo al principio, todas las
// ordenaciones del resto y la vuelta al 0. Sirve como comparación independiente.
static double cicloFuerzaBruta(const Matriz& C) {
    const int n = static_cast<int>(C.size());
    std::vector<int> resto(n - 1);
    std::iota(resto.begin(), resto.end(), 1);
    double mejor = INFINITY;
    do {
        double km = C[0][resto.front()] + C[resto.back()][0];
        for (int i = 1; i < n - 1; ++i) {
            km += C[resto[i - 1]][resto[i]];
        }
        mejor = std::min(mejor, km);
    } while (std::next_permutation(resto.begin(), resto.end()));
    return mejor;
}

static bool cerca(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}

int main() {
    bool todoBien = true;

    // 1. Ejemplo a mano: el mejor ciclo es 0-2-1-3-0 = 2 + 3 + 2 + 8 = 15
    const Matriz ejemplo = {{0, 9, 2, 8}, {9, 0, 3, 2}, {2, 3, 0, 9}, {8, 2, 9, 0}};
    const double kmEjemplo = ramificacionPoda(matrizCiclo(ejemplo)).km;
    std::printf("ejemplo de 4 circuitos: %.1f (esperado 15.0): %s\n", kmEjemplo,
                cerca(kmEjemplo, 15.0) ? "sí" : "NO");
    todoBien = todoBien && cerca(kmEjemplo, 15.0);

    // 2. Ramificación y poda en el ciclo = fuerza bruta de ciclos, en 20 subconjuntos de 2026
    const auto sedes = leerCalendario("data/calendarios/2026.csv");
    std::mt19937 azar(42);
    bool iguales = true;
    for (int prueba = 0; prueba < 20; ++prueba) {
        const int n = 5 + prueba % 5;  // de 5 a 9 circuitos
        std::vector<int> indices(sedes.size());
        std::iota(indices.begin(), indices.end(), 0);
        std::shuffle(indices.begin(), indices.end(), azar);
        std::vector<Circuito> subconjunto;
        for (int i = 0; i < n; ++i) {
            subconjunto.push_back(sedes[indices[i]]);
        }
        const Matriz C = matrizCostes(subconjunto);
        iguales = iguales && cerca(ramificacionPoda(matrizCiclo(C)).km, cicloFuerzaBruta(C));
    }
    std::printf("20 subconjuntos (semilla 42), ramificación y poda = fuerza bruta de ciclos: %s\n",
                iguales ? "sí" : "NO");
    todoBien = todoBien && iguales;

    // 3. En cada temporada: árbol <= óptimo <= heurísticas y aproximación <= 2 * árbol
    std::vector<std::string> calendarios;
    for (int anio = 2015; anio <= 2026; ++anio) {
        calendarios.push_back(std::to_string(anio));
    }
    calendarios.push_back("2026_planificado");
    for (const auto& nombre : calendarios) {
        const auto circuitos = leerCalendario("data/calendarios/" + nombre + ".csv");
        const Matriz C = matrizCostes(circuitos);
        const Matriz D = matrizCiclo(C);
        const int n = static_cast<int>(C.size());
        std::vector<int> todos(n);
        std::iota(todos.begin(), todos.end(), 0);

        const double arbol = costeMST(C, todos);
        const double optimo = ramificacionPoda(D).km;
        const double nn = vecinoMasCercano(D).km;
        const double dosopt = dosOpt(D, vecinoMasCercano(D).ruta).km;
        const double aprox = aproximacionArbol(D).km;
        const double eps = 1e-6;
        const bool cotas = arbol <= optimo + eps && optimo <= nn + eps &&
                           optimo <= dosopt + eps && optimo <= aprox + eps &&
                           aprox <= 2.0 * arbol + eps;

        // El orden oficial en el ciclo es el del camino más la vuelta a la primera carrera
        std::vector<int> oficial(n + 1);
        std::iota(oficial.begin(), oficial.end(), 0);
        std::vector<int> oficialCamino(n);
        std::iota(oficialCamino.begin(), oficialCamino.end(), 0);
        const bool vuelta = cerca(kmRuta(D, oficial), kmRuta(C, oficialCamino) + C[n - 1][0]);

        std::printf("%s: árbol %.1f <= óptimo %.1f <= aprox %.1f <= 2 * árbol %.1f: %s; "
                    "oficial = camino + vuelta: %s\n", nombre.c_str(), arbol, optimo, aprox,
                    2.0 * arbol, cotas ? "sí" : "NO", vuelta ? "sí" : "NO");
        todoBien = todoBien && cotas && vuelta;
    }

    // 4. Held-Karp da el mismo ciclo óptimo en 2026
    const double hk = heldKarp(matrizCiclo(matrizCostes(sedes))).km;
    std::printf("Held-Karp 2026 en el ciclo: %.1f km (esperado 61287.4): %s\n", hk,
                std::fabs(hk - 61287.4) < 0.05 ? "sí" : "NO");
    todoBien = todoBien && std::fabs(hk - 61287.4) < 0.05;

    std::printf(todoBien ? "Modelo ciclo: OK\n" : "Modelo ciclo: HAY ERRORES\n");
    return todoBien ? 0 : 1;
}
