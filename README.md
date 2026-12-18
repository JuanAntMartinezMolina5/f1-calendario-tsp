# F1: el calendario como problema del viajante

Proyecto de Algoritmos y Estructuras de Datos I (Universidad de Murcia, 2026/27).

**Pregunta:** ¿cuántos km podría ahorrarse la Fórmula 1 cada temporada si ordenara su calendario de forma óptima, y cuántos se pierden por cada restricción real?

## Equipo

- Persona A: Juan Antonio Martinez Molina. Datos (Python), Prim, heurísticas y visualización.
- Persona B: Raquel Garcia Paredes. Base en C++, métodos exactos y restricciones.

## Decisiones de modelado

- Grafo completo; peso = distancia haversine en km (R = 6371 km); matriz de costes.
- Modelo principal: camino con extremos fijos (Australia → Abu Dabi). Comparación: ciclo libre.
- Temporadas 2015–2026, más el calendario 2026 planificado (24 carreras).
- Bakú cuenta como circuito europeo.

## Datos

API Jolpica-F1: `https://api.jolpi.ca/ergast/f1/<año>/races.json`. Fecha de descarga: 18 de diciembre de 2026.

Formato de `data/calendarios/<año>.csv`: `ronda,circuit_id,nombre,pais,lat,lon,fecha`

## Compilar y ejecutar

- Compilar: `make`
- Ejecutar: `./tsp <calendario.csv> <algoritmo> <modelo>`

## Uso de la IA

Ver `docs/uso_ia.md`.
