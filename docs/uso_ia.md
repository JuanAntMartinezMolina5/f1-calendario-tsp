# Diario de uso de la IA

| Fecha | Quién | Herramienta | Qué pedimos | Qué usamos y qué cambiamos | Cómo lo verificamos |
| --- | --- | --- | --- | --- | --- |
| 2026-11-26 | A | Claude | Ideas de tema, datasets, viabilidad del cálculo exacto y guía del proyecto | Elegimos el tema y el plan; los cálculos de referencia los rehacemos nosotros | Comparando con nuestro programa |
| 2026-12-02 | A | Claude | Ficheros base del repositorio y pasos de Git/GitHub | Los usamos tal cual; adaptamos el README | Compilando con make |
| 2026-12-03 | B | ChatGPT | Ayuda para clonar el repositorio y entender e implementar la lectura del CSV, haversine, la matriz de costes, `kmRuta` y el comando `oficial camino`. | Incorporé el código por partes en `calendario.cpp`, declaré `kmRuta` en `grafo.hpp` e integré el comando en `main.cpp`. | Compilé con `make` y probé con cuatro circuitos. Verifiqué el orden de lectura, la simetría y la diagonal de la matriz, y el total de 21780.5 km con `./tsp data/calendarios/prueba.csv oficial camino`. |
| 2026-12-03 | B | ChatGPT | Ayuda para preparar el calendario planificado de 2026 y verificar su distancia. | Usé el anuncio original de la FIA para el orden y las fechas, y Jolpica para los datos de los circuitos. Preparé `2026_planificado.csv` con 24 carreras. | Comprobé que el programa lee las 24 filas de datos y que un cálculo separado en Python coincide con C++: 105522.2 km. |
| 2026-12-03 | B | ChatGPT | Explicación de ramificación y poda y propuesta de una implementación inicial con extremos fijos. | Incorporé la propuesta en `ramificacion_poda.cpp` y conecté `bb camino` al programa. La cota usa los km acumulados. | Compilé con `make`. En una matriz de cuatro nodos, `bb` mejoró el coste de 21 a 7 km. Con `prueba.csv`, `oficial` y `bb` dieron 21780.5 km. |
| 2026-12-18 | A | Claude | Revisión del código de B (PR #1 y ramificación y poda) e implementación de costeMST (Prim) | Código explicado paso a paso; corregí la fecha de Bakú en el PR #1 | tests/test_prim.cpp con valores esperados |
| 2026-12-18 | A | Claude | Vecino más cercano y 2-opt | Usado tal cual tras entenderlo | tests/test_heuristicas.cpp; valores comprobados con un cálculo independiente |
| 2026-12-18 | A | Claude | Fuerza bruta | Usado tal cual tras entenderlo | tests/test_fuerza_bruta.cpp; valores comprobados con un cálculo independiente |
| 2026-12-18 | A | Claude | Scripts de descarga y preparación de datos | Usado tal cual; apunté la fecha de descarga en el README | Número de carreras por temporada y km de 2026 con ./tsp |
| 2026-12-19 | A | Claude | Aproximación por árbol (Prim + preorden) y su cota en el modelo camino | Usado tal cual tras entender la demostración de la cota | tests/test_aproximacion.cpp |
