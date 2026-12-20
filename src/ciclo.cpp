#include "grafo.hpp"

// Modelo ciclo libre: la temporada vuelve al circuito de salida.
// Se añade al final una copia de la primera carrera (el vértice 0). Un camino que
// sale del 0, pasa por todas las carreras y acaba en la copia es un ciclo que vuelve
// al inicio. Así sirven sin cambios todos los algoritmos del modelo camino.
// Fijar el 0 como salida no pierde nada: cualquier ciclo se puede empezar en el 0.
Matriz matrizCiclo(const Matriz& C) {
    const std::size_t n = C.size();
    Matriz D(n + 1, std::vector<double>(n + 1, 0.0));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            D[i][j] = C[i][j];
        }
        D[i][n] = C[i][0];  // ir a la copia cuesta lo mismo que volver al 0
        D[n][i] = C[0][i];
    }
    return D;  // D[0][n] = 0: la copia está en el mismo sitio que el 0
}
