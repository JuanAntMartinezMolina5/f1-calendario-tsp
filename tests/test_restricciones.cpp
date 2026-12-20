#include "comun.hpp"

#include <limits>
#include <set>

namespace {
// Comprobación independiente sobre una ruta acabada. Europa forma un bloque
// si el ancho entre su primera y su última posición coincide con el recuento.
bool cumple(const std::vector<Circuito>& sedes, const std::vector<int>& ruta, int nivel) {
    const std::set<std::string> europeos{"Monaco","Spain","Austria","UK","Belgium","Hungary",
        "Netherlands","Italy","Azerbaijan","Germany","France","Portugal","Russia","Turkey"};
    const std::set<std::string> orientales{"Bahrain","Saudi Arabia","Qatar","UAE"};
    int primero = static_cast<int>(ruta.size()), ultimo = -1, cantidad = 0;
    for (int i = 0; i < static_cast<int>(ruta.size()); ++i) {
        const auto& sede = sedes[ruta[i]];
        if (nivel >= 2 && sede.id == "monaco" && ruta[i] != i) return false;
        if (europeos.count(sede.pais)) {
            primero = std::min(primero, i);
            ultimo = i;
            ++cantidad;
        }
        const int mes = std::stoi(sedes[i].fecha.substr(5, 2));
        if (nivel == 4 && orientales.count(sede.pais) && mes >= 6 && mes <= 8) return false;
    }
    return nivel < 3 || !cantidad || ultimo - primero + 1 == cantidad;
}

void contrastar(const std::vector<Circuito>& sedes) {
    const Matriz C = matrizCostes(sedes);
    for (int nivel = 1; nivel <= 4; ++nivel) {
        double esperado = std::numeric_limits<double>::infinity();
        std::vector<int> ruta(sedes.size());
        std::iota(ruta.begin(), ruta.end(), 0);
        do {
            if (cumple(sedes, ruta, nivel)) esperado = std::min(esperado, kmRuta(C, ruta));
        } while (std::next_permutation(ruta.begin() + 1, ruta.end() - 1));
        Resultado r{};
        try {
            r = ramificacionPodaRestricciones(C, sedes, nivel);
        } catch (const std::runtime_error& e) {
            exigir(std::string(e.what()) == "No hay ruta factible" && !std::isfinite(esperado),
                   "falsa inviabilidad");
            continue;
        }
        comprobarRuta(C, r);
        exigir(cumple(sedes, r.ruta, nivel), "restricción incumplida");
        exigir(std::abs(r.km - esperado) < 1e-7, "óptimo condicionado");
    }
}
} // namespace

int main() {
    const auto completo = leerCalendario("data/calendarios/2026.csv");
    const auto C = matrizCostes(completo);
    const double referencia[] = {52924.2, 57812.8, 61690.4, 61690.4};
    for (int nivel = 1; nivel <= 4; ++nivel) {
        const Resultado r = ramificacionPodaRestricciones(C, completo, nivel);
        comprobarRuta(C, r);
        exigir(cumple(completo, r.ruta, nivel), "validez de E4");
        exigir(std::abs(r.km - referencia[nivel - 1]) < 0.1, "referencia E4");
        std::cout << "E4 nivel " << nivel << ": " << std::fixed << std::setprecision(4)
                  << r.km << " km\n";
    }
    std::mt19937 azar(42);
    std::vector<Circuito> sedes;
    for (int i : {0, 1, 5, 6, 14, 17, 21, 22}) sedes.push_back(completo[i]);
    for (int k = 0; k < 20; ++k) {
        std::shuffle(sedes.begin(), sedes.end(), azar);
        // Hay huecos estivales incluso si las sedes se permutan.
        auto caso = sedes;
        caso[2].fecha = caso[3].fecha = "2026-07-12";
        contrastar(caso);
    }
    std::cout << "20 casos de ocho sedes por cuatro niveles frente a enumeración: OK\n";
}
