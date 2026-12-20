#include "comun.hpp"

int main() {
    std::cout << "Ramificación y poda\n";
    casosPequenos(ramificacionPoda);
    calendariosGrandes(ramificacionPoda);
    for (const std::string nombre : {"2026", "2026_planificado"}) {
        const auto C = matrizCostes(leerCalendario("data/calendarios/" + nombre + ".csv"));
        std::vector<int> todos(C.size());
        std::iota(todos.begin(), todos.end(), 0);
        const double mst = costeMST(C, todos);
        const double esperado = nombre == "2026" ? 43722.5 : 45055.7;
        exigir(std::abs(mst - esperado) < 0.1, "árbol mínimo en " + nombre);
        exigir(mst <= ramificacionPoda(C).km, "cota inferior de Prim");
        std::cout << "Prim " << nombre << ": " << mst << " km\n";
    }
}
