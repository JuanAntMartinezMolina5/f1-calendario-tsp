#ifndef PRUEBAS_COMUN_HPP
#define PRUEBAS_COMUN_HPP

#include "grafo.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>

inline void exigir(bool valor, const std::string& que) {
    if (!valor) throw std::runtime_error("Prueba fallida: " + que);
}

inline void comprobarRuta(const Matriz& C, const Resultado& r) {
    exigir(C.size() == r.ruta.size(), "longitud");
    if (C.empty()) {
        exigir(r.km == 0, "instancia vacía");
        return;
    }
    exigir(r.ruta.front() == 0 && r.ruta.back() == static_cast<int>(C.size()) - 1, "extremos");
    auto orden = r.ruta;
    std::sort(orden.begin(), orden.end());
    for (std::size_t i = 0; i < orden.size(); ++i) {
        exigir(orden[i] == static_cast<int>(i), "permutación");
    }
    exigir(std::abs(kmRuta(C, r.ruta) - r.km) < 1e-7, "coste de la ruta");
    exigir(std::isfinite(r.ms) && r.ms >= 0, "tiempo");
}

inline void casosPequenos(Resultado (*resolver)(const Matriz&)) {
    auto sedes = leerCalendario("data/calendarios/2026_planificado.csv");
    std::mt19937 generador(42);
    std::uniform_int_distribution<int> tamano(4, 9);
    for (int i = 0; i < 20; ++i) {
        const int n = tamano(generador);
        std::shuffle(sedes.begin(), sedes.end(), generador);
        const Matriz C = matrizCostes({sedes.begin(), sedes.begin() + n});
        const Resultado r = resolver(C);
        comprobarRuta(C, r);
        exigir(std::abs(r.km - fuerzaBruta(C).km) < 1e-7, "diferencia con fuerza bruta");
    }
    for (int n = 0; n < 4; ++n) {
        Matriz C = matrizCostes({sedes.begin(), sedes.begin() + n});
        comprobarRuta(C, resolver(C));
    }
    const Matriz ejemplo{{0,9,2,8},{9,0,3,2},{2,3,0,9},{8,2,9,0}};
    const auto r = resolver(ejemplo);
    exigir(r.ruta == std::vector<int>({0,2,1,3}) && r.km == 7, "caso de 21 a 7");
    std::cout << "20 subconjuntos, semilla 42, frente a fuerza bruta + 5 casos básicos: OK\n";
}

inline void calendariosGrandes(Resultado (*resolver)(const Matriz&)) {
    for (const std::string nombre : {"2026_planificado", "2026"}) {
        const auto sedes = leerCalendario("data/calendarios/" + nombre + ".csv");
        const auto C = matrizCostes(sedes);
        const auto r = resolver(C);
        comprobarRuta(C, r);
        const double esperado = nombre == "2026" ? 52924.2 : 54693.1;
        exigir(std::abs(r.km - esperado) < 0.1, "referencia de " + nombre);
        std::cout << nombre << ": " << std::fixed << std::setprecision(4) << r.km << " km\n";
    }
}
#endif
