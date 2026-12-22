#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <string>
#include <vector>

// Matriz de costes: C[i][j] = distancia en km entre los circuitos i y j
using Matriz = std::vector<std::vector<double>>;

struct Circuito {
    std::string id, nombre, pais, fecha;
    double lat, lon;
};

struct Resultado {
    std::vector<int> ruta;  // índices de los circuitos en orden de visita
    double km;              // longitud total de la ruta
    double ms;              // tiempo del algoritmo en milisegundos
};

// ---- Raquel: lectura de datos, matriz de costes y métodos exactos ----
std::vector<Circuito> leerCalendario(const std::string& fichero);
Matriz matrizCostes(const std::vector<Circuito>& circuitos);
double kmRuta(const Matriz& C, const std::vector<int>& ruta);
Resultado ramificacionPoda(const Matriz& C);
bool verificarFloyd(const Matriz& C);
Resultado heldKarp(const Matriz& C);
Resultado ramificacionPodaRestricciones(const Matriz& C, const std::vector<Circuito>& circuitos, int nivel);
// ---- Juan Antonio: árbol de expansión mínimo, heurísticas y ciclo ----
// Coste del árbol de expansión mínimo (Prim) del subconjunto `nodos`
double costeMST(const Matriz& C, const std::vector<int>& nodos);
// Heurísticas del modelo camino (extremos 0 y n-1 fijos)
Resultado vecinoMasCercano(const Matriz& C);
Resultado dosOpt(const Matriz& C, std::vector<int> ruta);
// Fuerza bruta (solo para pruebas, n <= 12)
Resultado fuerzaBruta(const Matriz& C);
// Aproximación por árbol: Prim + recorrido en preorden (BPP)
Resultado aproximacionArbol(const Matriz& C);
// Modelo ciclo: la misma matriz con una copia del vértice 0 al final
Matriz matrizCiclo(const Matriz& C);

#endif
