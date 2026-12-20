#include <iostream>
#include "grafo.hpp"
#include <chrono>
#include <exception>
#include <iomanip>
#include <numeric>
#include <algorithm>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <calendario.csv> <algoritmo> <modelo>\n";
        return 1;
    }
    const std::string algoritmo = argv[2];
    const std::string modelo = argv[3];

    const std::vector<std::string> algoritmos = {"oficial", "bb", "nn", "2opt", "aprox", "fuerza", "hk", "bbr2", "bbr3", "bbr4"};
    // Las restricciones (bbr2, bbr3 y bbr4) dependen de las rondas: solo valen en el camino
    const bool conRestricciones = algoritmo.rfind("bbr", 0) == 0;
    const bool modeloValido = modelo == "camino" || (modelo == "ciclo" && !conRestricciones);
    if (std::find(algoritmos.begin(), algoritmos.end(), algoritmo) == algoritmos.end() || !modeloValido) {
        std::cerr << "Algoritmos: oficial, bb, nn, 2opt, aprox, fuerza, hk, bbr2, bbr3, bbr4. "
                     "Modelos: camino o ciclo (bbr2, bbr3 y bbr4 solo con camino)\n";
        return 1;
    }

    try {
        const auto circuitos = leerCalendario(argv[1]);
        // En el ciclo, la matriz lleva una copia de la primera carrera al final (ver ciclo.cpp)
        const Matriz costes = modelo == "ciclo" ? matrizCiclo(matrizCostes(circuitos))
                                                : matrizCostes(circuitos);

                Resultado resultado{};
        if (algoritmo == "bb") {
            resultado = ramificacionPoda(costes);
        } else if (algoritmo == "nn") {
            resultado = vecinoMasCercano(costes);
        } else if (algoritmo == "2opt") {
            const Resultado inicial = vecinoMasCercano(costes);
            resultado = dosOpt(costes, inicial.ruta);
            resultado.ms += inicial.ms;  // el tiempo incluye construir la ruta inicial
        } else if (algoritmo == "aprox") {
            resultado = aproximacionArbol(costes);
        } else if (algoritmo == "fuerza") {
            resultado = fuerzaBruta(costes);
        } else if (algoritmo == "hk") {
            resultado = heldKarp(costes);
        } else if (algoritmo == "bbr2" || algoritmo == "bbr3" || algoritmo == "bbr4") {
            const int nivel = std::stoi(algoritmo.substr(3));  // "bbr4" -> 4
            resultado = ramificacionPodaRestricciones(costes, circuitos, nivel);
        } else {
            const auto inicio = std::chrono::steady_clock::now();
            resultado.ruta.resize(costes.size());  // en el ciclo incluye la copia del 0
            std::iota(resultado.ruta.begin(), resultado.ruta.end(), 0);
            resultado.km = kmRuta(costes, resultado.ruta);
            const auto fin = std::chrono::steady_clock::now();
            resultado.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
        }

        auto ruta = resultado.ruta;
        if (modelo == "ciclo") {
            ruta.back() = 0;  // la copia es la vuelta a la primera carrera
        }
        const double km = resultado.km;
        const double ms = resultado.ms;

        std::cout << "-,-," << algoritmo << ',' << modelo << ','
                  << circuitos.size() << ',' << std::fixed << std::setprecision(1)
                  << km << ',' << std::setprecision(6) << ms << ',';

        for (std::size_t i = 0; i < ruta.size(); ++i) {
            if (i > 0) {
                std::cout << '-';
            }
            std::cout << ruta[i];
        }
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
