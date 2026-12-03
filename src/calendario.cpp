#include <algorithm>
#include <cmath>
#include "grafo.hpp"
#include <sstream>
#include <fstream>
#include <stdexcept>

std::vector<Circuito> leerCalendario(const std::string& fichero) {
    std::ifstream entrada(fichero);
    if (!entrada) {
        throw std::runtime_error("No se pudo abrir el calendario: " + fichero);
    }

    std::string linea;
    std::getline(entrada, linea);  // La primera línea contiene los nombres de las columnas.

    std::vector<Circuito> circuitos;
    while (std::getline(entrada, linea)) {
    if (!linea.empty() && linea.back() == '\r') {
        linea.pop_back();
    }
    if (linea.empty()) {
        continue;
    }

    std::istringstream fila(linea);
    Circuito circuito{};
    std::string ronda, latitud, longitud;

    if (!std::getline(fila, ronda, ',') ||
        !std::getline(fila, circuito.id, ',') ||
        !std::getline(fila, circuito.nombre, ',') ||
        !std::getline(fila, circuito.pais, ',') ||
        !std::getline(fila, latitud, ',') ||
        !std::getline(fila, longitud, ',') ||
        !std::getline(fila, circuito.fecha)) {
        throw std::runtime_error("Fila incompleta en el calendario: " + linea);
    }

    circuito.lat = std::stod(latitud);
    circuito.lon = std::stod(longitud);
    circuitos.push_back(circuito);
}
    return circuitos;
}

static double haversine(const Circuito& origen, const Circuito& destino) {
    constexpr double radioTierraKm = 6371.0;
    constexpr double gradosARadianes = 3.14159265358979323846 / 180.0;

    const double latOrigen = origen.lat * gradosARadianes;
    const double latDestino = destino.lat * gradosARadianes;
    const double diferenciaLat = latDestino - latOrigen;
    const double diferenciaLon = (destino.lon - origen.lon) * gradosARadianes;

    const double senoLat = std::sin(diferenciaLat / 2.0);
    const double senoLon = std::sin(diferenciaLon / 2.0);
    const double a = senoLat * senoLat
                   + std::cos(latOrigen) * std::cos(latDestino) * senoLon * senoLon;

    const double angulo = 2.0 * std::asin(std::sqrt(std::clamp(a, 0.0, 1.0)));
    return radioTierraKm * angulo;
}

Matriz matrizCostes(const std::vector<Circuito>& circuitos) {
    const std::size_t n = circuitos.size();
    Matriz costes(n, std::vector<double>(n, 0.0));

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            const double km = haversine(circuitos[i], circuitos[j]);
            costes[i][j] = km;
            costes[j][i] = km;
        }
    }

    return costes;
}

double kmRuta(const Matriz& C, const std::vector<int>& ruta) {
    double total = 0.0;

    for (std::size_t i = 1; i < ruta.size(); ++i) {
        total += C[ruta[i - 1]][ruta[i]];
    }

    return total;
}
