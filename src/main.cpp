#include <iostream>
#include "grafo.hpp"
#include <chrono>
#include <exception>
#include <iomanip>
#include <numeric>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <calendario.csv> <algoritmo> <modelo>\n";
        return 1;
    }
        const std::string algoritmo = argv[2];
    const std::string modelo = argv[3];

    if ((algoritmo != "oficial" && algoritmo != "bb") || modelo != "camino") {
        std::cerr << "Comandos disponibles: oficial camino, bb camino\n";
        return 1;
    }

    try {
        const auto circuitos = leerCalendario(argv[1]);
        const Matriz costes = matrizCostes(circuitos);

                Resultado resultado{};
        if (algoritmo == "bb") {
            resultado = ramificacionPoda(costes);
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
