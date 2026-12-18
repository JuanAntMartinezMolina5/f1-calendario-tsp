#include <limits>
#include "grafo.hpp"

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
