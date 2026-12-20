#include "comun.hpp"

// Matrices con empates, aristas de coste cero y, en general, sin triangular.
// Las dos cotas de árbol usadas por la poda también son válidas en este caso.
int main() {
    std::mt19937 azar(42);
    std::uniform_int_distribution<int> peso(0, 40);
    for (int k = 0; k < 140; ++k) {
        const int n = 4 + k % 6;
        Matriz C(n, std::vector<double>(n));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) C[i][j] = C[j][i] = peso(azar);
        }
        const auto referencia = fuerzaBruta(C);
        const auto bb = ramificacionPoda(C);
        const auto hk = heldKarp(C);
        const auto nn = vecinoMasCercano(C);
        const auto opt = dosOpt(C, nn.ruta);
        const auto aprox = aproximacionArbol(C);
        for (const auto* p : {&referencia, &bb, &hk, &nn, &opt, &aprox}) comprobarRuta(C, *p);
        exigir(bb.km == referencia.km && hk.km == referencia.km, "óptimos enteros");
        exigir(opt.km <= nn.km && opt.km >= referencia.km, "mejora local");
        exigir(aprox.km >= referencia.km, "árbol frente al óptimo");
        exigir(costeMST(C, referencia.ruta) <= referencia.km, "cota por árbol");
    }
    std::cout << "140 matrices simétricas frente a enumeración, NN, 2-opt y Prim: OK\n";
}
