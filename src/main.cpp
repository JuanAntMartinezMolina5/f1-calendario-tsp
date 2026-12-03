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

    if (algoritmo != "oficial" || modelo != "camino") {
        std::cerr << "Por ahora solo está disponible: oficial camino\n";
        return 1;
    }

    try {
        const auto circuitos = leerCalendario(argv[1]);
        const Matriz costes = matrizCostes(circuitos);

        const auto inicio = std::chrono::steady_clock::now();
        std::vector<int> ruta(circuitos.size());
        std::iota(ruta.begin(), ruta.end(), 0);
        const double km = kmRuta(costes, ruta);
        const auto fin = std::chrono::steady_clock::now();
        const double ms = std::chrono::duration<double, std::milli>(fin - inicio).count();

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
