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
    if (std::find(algoritmos.begin(), algoritmos.end(), algoritmo) == algoritmos.end() || modelo != "camino") {
        std::cerr << "Algoritmos: oficial, bb, nn, 2opt, aprox, fuerza, hk, bbr2, bbr3, bbr4. Modelo: camino\n";
        return 1;
    }

    try {
        const auto circuitos = leerCalendario(argv[1]);
        const Matriz costes = matrizCostes(circuitos);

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
            resultado.ruta.resize(circuitos.size());
            std::iota(resultado.ruta.begin(), resultado.ruta.end(), 0);
            resultado.km = kmRuta(costes, resultado.ruta);
            const auto fin = std::chrono::steady_clock::now();
            resultado.ms = std::chrono::duration<double, std::milli>(fin - inicio).count();
        }

        const auto& ruta = resultado.ruta;
        const double km = resultado.km;
        const double ms = resultado.ms;

        std::cout << "-,-," << algoritmo << ',' << modelo << ','
                  << ruta.size() << ',' << std::fixed << std::setprecision(1)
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
