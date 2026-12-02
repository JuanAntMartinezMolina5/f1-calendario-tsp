#include <iostream>
#include "grafo.hpp"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <calendario.csv> <algoritmo> <modelo>\n";
        return 1;
    }
    // Pendiente: leer el calendario, construir la matriz y lanzar el algoritmo
    return 0;
}
