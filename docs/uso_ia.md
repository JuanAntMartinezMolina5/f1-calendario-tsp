# Diario de uso de la IA

| Fecha | Quién | Herramienta | Qué pedimos | Qué usamos y qué cambiamos | Cómo lo verificamos |
| --- | --- | --- | --- | --- | --- |
| 2026-11-26 | A | Claude | Ideas de tema, datasets, viabilidad del cálculo exacto y guía del proyecto | Elegimos el tema y el plan; los cálculos de referencia los rehacemos nosotros | Comparando con nuestro programa |
| 2026-12-02 | A | Claude | Ficheros base del repositorio y pasos de Git/GitHub | Los usamos tal cual; adaptamos el README | Compilando con make |
| 2026-12-03 | B | ChatGPT | Ayuda para clonar el repositorio y entender e implementar la lectura del CSV, haversine, la matriz de costes, `kmRuta` y el comando `oficial camino`. | Incorporé el código por partes en `calendario.cpp`, declaré `kmRuta` en `grafo.hpp` e integré el comando en `main.cpp`. | Compilé con `make` y probé con cuatro circuitos. Verifiqué el orden de lectura, la simetría y la diagonal de la matriz, y el total de 21780.5 km con `./tsp data/calendarios/prueba.csv oficial camino`. |
| 2026-12-03 | B | ChatGPT | Ayuda para preparar el calendario planificado de 2026 y verificar su distancia. | Usé el anuncio original de la FIA para el orden y las fechas, y Jolpica para los datos de los circuitos. Preparé `2026_planificado.csv` con 24 carreras. | Comprobé que el programa lee las 24 filas de datos y que un cálculo separado en Python coincide con C++: 105522.2 km. |
