#include "grafo.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace {
using Mascara = std::uint64_t;
using Reloj = std::chrono::steady_clock;
enum class Gira { pendiente, enCurso, terminada };

Mascara bit(int i) {
    return Mascara{1} << i;
}

const std::unordered_set<std::string> europa{
    "Monaco", "Spain", "Austria", "UK", "Belgium", "Hungary", "Netherlands",
    "Italy", "Azerbaijan", "Germany", "France", "Portugal", "Russia", "Turkey"
};
const std::unordered_set<std::string> oriente{"Bahrain", "Saudi Arabia", "Qatar", "UAE"};

// Las fechas pertenecen a los huecos. El país y el id pertenecen a la carrera.
struct Reglas {
    int nivel;
    Mascara europeos = 0;
    Mascara orientales = 0;
    Mascara verano = 0;
    int monaco = -1;

    Reglas(int nivel, const std::vector<Circuito>& sedes) : nivel(nivel) {
        if (nivel == 1) return;
        for (int i = 0; i < static_cast<int>(sedes.size()); ++i) {
            const Circuito& s = sedes[i];
            if (s.id == "monaco") monaco = i;
            if (europa.count(s.pais)) europeos |= bit(i);
            if (oriente.count(s.pais)) orientales |= bit(i);
            if (nivel == 4) {
                if (s.fecha.size() != 10 || s.fecha[4] != '-' || s.fecha[7] != '-') {
                    throw std::invalid_argument("E4 requiere fechas AAAA-MM-DD");
                }
                const std::string mes = s.fecha.substr(5, 2);
                if (mes < "01" || mes > "12") throw std::invalid_argument("Mes inválido");
                if (mes >= "06" && mes <= "08") verano |= bit(i);
            }
        }
    }

    bool colocar(int sede, int hueco, Gira& gira) const {
        if (nivel >= 2 && (sede == monaco) != (hueco == monaco)) return false;
        if (nivel >= 3) {
            if (europeos & bit(sede)) {
                if (gira == Gira::terminada) return false;
                gira = Gira::enCurso;
            } else if (gira == Gira::enCurso) {
                gira = Gira::terminada;
            }
        }
        return nivel < 4 || !(orientales & bit(sede)) || !(verano & bit(hueco));
    }

    bool valida(const std::vector<int>& ruta) const {
        Gira gira = Gira::pendiente;
        for (int i = 0; i < static_cast<int>(ruta.size()); ++i) {
            if (!colocar(ruta[i], i, gira)) return false;
        }
        return true;
    }
};

class Busqueda {
    const Matriz& C;
    const Reglas& reglas;
    const int fin;
    Resultado mejor{};
    std::vector<int> ruta;
    std::vector<std::vector<int>> vecinos;
    std::unordered_map<Mascara, double> arboles;
    // Un prefijo que llega más caro al mismo estado nunca mejora el resultado.
    std::vector<std::unordered_map<Mascara, double>> prefijos;

    double arbol(Mascara conjunto) {
        auto dato = arboles.find(conjunto);
        if (dato != arboles.end()) return dato->second;
        std::vector<int> nodos;
        for (int v = 0; v <= fin; ++v) {
            if (conjunto & bit(v)) nodos.push_back(v);
        }
        const double coste = costeMST(C, nodos);
        if (arboles.size() < 1000000) arboles.emplace(conjunto, coste);
        return coste;
    }

    bool descartable(int actual, Mascara pendientes, double acumulado) {
        // El resto de cualquier camino es un árbol que conecta estos vértices.
        const double limite = mejor.km - acumulado;
        if (arbol(pendientes | bit(actual) | bit(fin)) > limite + 1e-9) return true;

        // Al quitar ambos extremos queda un camino sobre los pendientes. Hay
        // que pagar también una conexión desde el actual y otra hacia la meta.
        double entrada = std::numeric_limits<double>::infinity();
        double salida = entrada;
        for (int i = 1; i < fin; ++i) {
            if (pendientes & bit(i)) {
                entrada = std::min(entrada, C[actual][i]);
                salida = std::min(salida, C[i][fin]);
            }
        }
        return arbol(pendientes) + entrada + salida > limite + 1e-9;
    }

    void buscar(int actual, Mascara pendientes, double acumulado, Gira gira) {
        if (acumulado >= mejor.km) return;
        if (!pendientes) {
            const double total = acumulado + C[actual][fin];
            if (total < mejor.km && reglas.colocar(fin, fin, gira)) {
                mejor.km = total;
                mejor.ruta = ruta;
                mejor.ruta.push_back(fin);
            }
            return;
        }
        // El tamaño de pendientes fija el siguiente hueco. En un prefijo válido,
        // los europeos visitados y el nodo actual determinan el estado de la gira.
        auto& costes = prefijos[actual];
        auto previo = costes.find(pendientes);
        if (previo != costes.end()) {
            if (previo->second <= acumulado) return;
            previo->second = acumulado;
        } else if (costes.size() < 160000) {
            costes.emplace(pendientes, acumulado);
        }
        if (descartable(actual, pendientes, acumulado)) return;

        const int hueco = static_cast<int>(ruta.size());
        for (int v : vecinos[actual]) {
            if (!(pendientes & bit(v))) continue;
            Gira siguiente = gira;
            if (!reglas.colocar(v, hueco, siguiente)) continue;
            const Mascara resto = pendientes ^ bit(v);
            if (siguiente == Gira::terminada && (resto & reglas.europeos)) continue;
            ruta.push_back(v);
            buscar(v, resto, acumulado + C[actual][v], siguiente);
            ruta.pop_back();
        }
    }

public:
    Busqueda(const Matriz& matriz, const Reglas& restricciones)
        : C(matriz), reglas(restricciones), fin(static_cast<int>(C.size()) - 1),
          vecinos(C.size()), prefijos(C.size()) {}

    Resultado resolver() {
        std::vector<int> oficial(C.size());
        std::iota(oficial.begin(), oficial.end(), 0);
        if (reglas.valida(oficial)) {
            mejor.ruta = oficial;
            mejor.km = kmRuta(C, oficial);
        } else {
            // Una solución inicial no factible no puede usarse de cota superior.
            mejor.km = std::numeric_limits<double>::infinity();
        }
        if (fin >= 2) {
            if (reglas.nivel == 1) {
                auto inicial = dosOpt(C, vecinoMasCercano(C).ruta);
                if (inicial.km < mejor.km) mejor = std::move(inicial);
            }
            Mascara pendientes = 0;
            for (int v = 1; v < fin; ++v) pendientes |= bit(v);
            for (int u = 0; u < fin; ++u) {
                for (int v = 1; v < fin; ++v) {
                    if (u != v) vecinos[u].push_back(v);
                }
                std::stable_sort(vecinos[u].begin(), vecinos[u].end(),
                    [&](int a, int b) { return C[u][a] < C[u][b]; });
            }
            Gira gira = Gira::pendiente;
            ruta.push_back(0);
            if (reglas.colocar(0, 0, gira)) buscar(0, pendientes, 0.0, gira);
        }
        if (!std::isfinite(mejor.km)) throw std::runtime_error("No hay ruta factible");
        return mejor;
    }
};
} // namespace

Resultado ramificacionPodaRestricciones(const Matriz& C,
        const std::vector<Circuito>& circuitos, int nivel) {
    const auto inicio = Reloj::now();
    if (nivel < 1 || nivel > 4) throw std::invalid_argument("Nivel fuera de 1..4");
    if (C.size() > 64) throw std::invalid_argument("La máscara de BB admite hasta 64 nodos");
    if (nivel > 1 && C.size() != circuitos.size()) {
        throw std::invalid_argument("Faltan datos de las carreras para aplicar las reglas");
    }
    const Reglas reglas(nivel, circuitos);
    Resultado resultado = Busqueda(C, reglas).resolver();
    resultado.ms = std::chrono::duration<double, std::milli>(Reloj::now() - inicio).count();
    return resultado;
}

Resultado ramificacionPoda(const Matriz& C) {
    return ramificacionPodaRestricciones(C, {}, 1);
}
