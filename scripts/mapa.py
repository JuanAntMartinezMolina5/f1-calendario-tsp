"""Mapa del experimento E5: rutas del calendario 2026 planificado y disputado,
en su orden oficial y en el óptimo. Genera figures/E5_mapa.html (ábrelo en el
navegador; para la memoria, haz una captura). Las líneas son rectas en el mapa:
no siguen la ruta real del avión. Los km se calculan con haversine en C++."""
import csv
from pathlib import Path

import folium

RAIZ = Path(__file__).resolve().parent.parent
CAPAS = [  # (calendario, algoritmo, nombre de la capa, color, visible al abrir)
    ("2026_planificado", "oficial", "2026 planificado: orden oficial", "#6b6b6b", False),
    ("2026", "oficial", "2026 disputado: orden oficial", "#257de0", True),
    ("2026", "bb", "2026 disputado: orden óptimo", "#f47230", True),
]


def leer_csv(ruta):
    with open(ruta, encoding="utf-8") as f:
        return list(csv.DictReader(f))


def tramos(puntos):
    """Divide la ruta en tramos que no dan la vuelta al mapa: si un tramo cruza
    el Pacífico por la línea de cambio de fecha (más de 180° de longitud), se
    parte en dos por el borde del mapa."""
    resultado = [[puntos[0]]]
    for (lat1, lon1), (lat2, lon2) in zip(puntos, puntos[1:]):
        if abs(lon2 - lon1) <= 180:
            resultado[-1].append((lat2, lon2))
        else:
            borde = 180 if lon1 > 0 else -180
            lon2_continua = lon2 + 360 if lon1 > 0 else lon2 - 360
            t = (borde - lon1) / (lon2_continua - lon1)
            lat_borde = lat1 + t * (lat2 - lat1)
            resultado[-1].append((lat_borde, borde))
            resultado.append([(lat_borde, -borde), (lat2, lon2)])
    return resultado


def main():
    rutas = {(f["temporada"], f["algoritmo"]): [int(i) for i in f["ruta"].split("-")]
             for f in leer_csv(RAIZ / "results" / "E5.csv")}
    mapa = folium.Map(location=[25, 20], zoom_start=2)

    for calendario, algoritmo, nombre, color, visible in CAPAS:
        circuitos = leer_csv(RAIZ / "data" / "calendarios" / f"{calendario}.csv")
        orden = rutas[(calendario, algoritmo)]
        puntos = [(float(circuitos[i]["lat"]), float(circuitos[i]["lon"])) for i in orden]
        capa = folium.FeatureGroup(name=nombre, show=visible)
        folium.PolyLine(tramos(puntos), color=color, weight=2.5, opacity=0.9).add_to(capa)
        for paso, (i, punto) in enumerate(zip(orden, puntos), start=1):
            folium.CircleMarker(punto, radius=4, color=color, fill=True, fill_opacity=1,
                                tooltip=f"{paso}. {circuitos[i]['nombre']} ({circuitos[i]['pais']})").add_to(capa)
        capa.add_to(mapa)

    folium.LayerControl(collapsed=False).add_to(mapa)
    (RAIZ / "figures").mkdir(exist_ok=True)
    mapa.save(RAIZ / "figures" / "E5_mapa.html")
    print("Mapa guardado en figures/E5_mapa.html")


if __name__ == "__main__":
    main()
