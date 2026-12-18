#include <limits>
#include "grafo.hpp"
#include <chrono>

// Coste del árbol de expansión mínimo del subconjunto `nodos`, con el
// algoritmo de Prim sobre la matriz de costes C (versión O(k^2), diap. 45).
double costeMST(const Matriz& C, const std::vector<int>& nodos) {
    const std::size_t k = nodos.size();
    if (k <= 1) {
        return 0.0;
    }

    const double INFINITO = std::numeric_limits<double>::infinity();
    // menorCoste[i]: coste de la arista más barata que une nodos[i] con el árbol
    std::vector<double> menorCoste(k, INFINITO);
    std::vector<bool> enArbol(k, false);
    menorCoste[0] = 0.0;  // el árbol empieza en el primer nodo
    double total = 0.0;

    for (std::size_t paso = 0; paso < k; ++paso) {
        // 1. Buscar el nodo que no está en el árbol con menor coste de unión
        std::size_t v = k;
        for (std::size_t i = 0; i < k; ++i) {
            if (!enArbol[i] && (v == k || menorCoste[i] < menorCoste[v])) {
                v = i;
            }
        }

        // 2. Añadirlo al árbol
        enArbol[v] = true;
        total += menorCoste[v];

        // 3. Recalcular menorCoste del resto de nodos
        for (std::size_t w = 0; w < k; ++w) {
            const double coste = C[nodos[v]][nodos[w]];
            if (!enArbol[w] && coste < menorCoste[w]) {
                menorCoste[w] = coste;
            }
        }
    }

    return total;
}

// Aproximación por árbol (modelo camino): construye el árbol de expansión
// mínimo con Prim desde el circuito 0, lo recorre en preorden (BPP) y deja el
// último circuito (n-1) para el final. Garantía: en el ciclo, el preorden nunca
// supera 2 veces el óptimo; en el camino, nunca supera 2*MST + C[0][n-1].
Resultado aproximacionArbol(const Matriz& C) {
    const auto inicio = std::chrono::steady_clock::now();
    const int n = static_cast<int>(C.size());
    Resultado r{};

    if (n <= 2) {
        for (int i = 0; i < n; ++i) {
            r.ruta.push_back(i);
        }
    } else {
        // 1. Prim desde el 0, guardando masCercano[w]: el vértice del árbol al que se une w
        const double INFINITO = std::numeric_limits<double>::infinity();
        std::vector<double> menorCoste(n, INFINITO);
        std::vector<int> masCercano(n, 0);
        std::vector<bool> enArbol(n, false);
        menorCoste[0] = 0.0;

        for (int paso = 0; paso < n; ++paso) {
            int v = -1;
            for (int i = 0; i < n; ++i) {
                if (!enArbol[i] && (v == -1 || menorCoste[i] < menorCoste[v])) {
                    v = i;
                }
            }
            enArbol[v] = true;
            for (int w = 0; w < n; ++w) {
                if (!enArbol[w] && C[v][w] < menorCoste[w]) {
                    menorCoste[w] = C[v][w];
                    masCercano[w] = v;
                }
            }
        }

        // 2. Hijos de cada vértice en el árbol
        std::vector<std::vector<int>> hijos(n);
        for (int w = 1; w < n; ++w) {
            hijos[masCercano[w]].push_back(w);
        }

        // 3. Recorrido en preorden (BPP) con una pila, saltándose el último circuito
        std::vector<int> pila{0};
        while (!pila.empty()) {
            const int v = pila.back();
            pila.pop_back();
            if (v != n - 1) {
                r.ruta.push_back(v);
            }
            for (auto it = hijos[v].rbegin(); it != hijos[v].rend(); ++it) {
                pila.push_back(*it);  // al revés, para visitar los hijos en orden
            }
        }
        r.ruta.push_back(n - 1);  // el último circuito, al final
    }

    r.km = kmRuta(C, r.ruta);
    const auto fin = std::chrono::steady_clock::now();
    r.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
    return r;
}
