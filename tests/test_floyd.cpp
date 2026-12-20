#include "comun.hpp"

int main() {
    std::cout << "Floyd, tolerancia 1e-9 km\n";
    for (int anio = 2015; anio <= 2026; ++anio) {
        const auto sedes = leerCalendario("data/calendarios/" + std::to_string(anio) + ".csv");
        const auto C = matrizCostes(sedes);
        const bool ok = verificarFloyd(C);
        std::cout << anio << ": " << std::boolalpha << ok << '\n';
        exigir(ok, "Floyd en " + std::to_string(anio));
        for (std::size_t i = 0; i < C.size(); ++i) {
            exigir(C[i][i] == 0, "diagonal");
            for (std::size_t j = 0; j < C.size(); ++j) exigir(C[i][j] == C[j][i], "simetría");
        }
    }
    Matriz artificial{{0, 1, 4}, {1, 0, 1}, {4, 1, 0}};
    exigir(!verificarFloyd(artificial), "debe detectar el atajo 0-1-2");
    artificial[0][2] = artificial[2][0] = 2.0 + 1e-10;
    exigir(verificarFloyd(artificial), "debe admitir el error de redondeo");
    std::cout << "Control con atajo y control de tolerancia: OK\n";
}
