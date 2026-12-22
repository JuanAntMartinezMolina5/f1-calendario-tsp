# F1: el calendario como problema del viajante

Proyecto de Algoritmos y Estructuras de Datos I (Universidad de Murcia, 2026/27).

**Pregunta:** ¿cuántos km podría ahorrarse la Fórmula 1 cada temporada si ordenara su calendario de forma óptima, y cuántos se pierden por cada restricción real?

## Equipo

- Juan Antonio Martínez Molina: datos (Python), Prim, heurísticas, aproximación, ciclo libre y visualización (experimentos E1, E5 y E6).
- Raquel García Paredes: lectura del calendario y matriz de costes en C++, métodos exactos, Floyd y restricciones (experimentos E2, E3 y E4).

## Decisiones de modelado

- Grafo completo; peso = distancia haversine en km (R = 6371 km); matriz de costes.
- Modelo principal: camino con extremos fijos (la primera y la última carrera de cada temporada). Comparación: ciclo libre.
- Temporadas 2015–2026, más el calendario 2026 planificado (24 carreras).
- Bakú cuenta como circuito europeo.

## Datos

API Jolpica-F1: `https://api.jolpi.ca/ergast/f1/<año>/races.json`. Fecha de descarga: 18 de diciembre de 2026.

Formato de `data/calendarios/<año>.csv`: `ronda,circuit_id,nombre,pais,lat,lon,fecha`

## Compilar y ejecutar

```bash
make
./tsp <calendario.csv> <algoritmo> <modelo>
```

- Algoritmos: `oficial`, `bb` (ramificación y poda), `hk` (Held-Karp), `nn` (vecino más cercano), `2opt`, `aprox` (árbol de Prim y preorden), `fuerza` (hasta 12 circuitos), `bbr2`, `bbr3` y `bbr4` (restricciones de E4).
- Modelos: `camino` o `ciclo` (`bbr2`–`bbr4` solo con `camino`).
- Salida: una línea CSV con algoritmo, modelo, carreras, km, milisegundos y ruta.

Ejemplo: `./tsp data/calendarios/2026.csv bb camino` da 52924.2 km.

## Pruebas

```bash
make
for t in tests/test_*.cpp; do n=$(basename $t .cpp); g++ -O2 -std=c++17 -Wall -Wextra -Isrc $t $(ls src/*.cpp | grep -v main.cpp) -o build/$n && ./build/$n; done
```

## Reproducir los experimentos

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
make
python3 scripts/experimentos_e1_e5.py   # E1 y E5
python3 scripts/graficas_e1_e5.py
python3 scripts/mapa.py
python3 scripts/experimentos_e2_e4.py   # E2, E3 y E4
python3 scripts/graficas_e2_e4.py
python3 scripts/experimento_e6.py       # E6
```

Los resultados se guardan en `results/` y las figuras en `figures/`. Los km salen siempre iguales; los tiempos dependen del ordenador.

## Uso de la IA

Ver `docs/uso_ia.md`.
