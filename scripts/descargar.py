"""Descarga el calendario de cada temporada desde la API Jolpica-F1 y lo guarda
tal cual en data/raw/<año>.json. Si el fichero ya existe, no lo vuelve a
descargar: así los datos quedan congelados y el proyecto es reproducible."""
import json
import time
import urllib.request
from pathlib import Path

TEMPORADAS = range(2015, 2027)
URL = "https://api.jolpi.ca/ergast/f1/{}/races.json?limit=100"
CARPETA = Path(__file__).resolve().parent.parent / "data" / "raw"


def main():
    CARPETA.mkdir(parents=True, exist_ok=True)
    for anio in TEMPORADAS:
        destino = CARPETA / f"{anio}.json"
        if destino.exists():
            print(f"{anio}: ya descargado")
            continue
        peticion = urllib.request.Request(
            URL.format(anio), headers={"User-Agent": "f1-calendario-tsp (proyecto AED1)"})
        with urllib.request.urlopen(peticion, timeout=30) as respuesta:
            datos = json.load(respuesta)
        destino.write_text(json.dumps(datos, ensure_ascii=False, indent=1), encoding="utf-8")
        print(f"{anio}: {len(datos['MRData']['RaceTable']['Races'])} carreras")
        time.sleep(0.5)  # la API admite como máximo 4 peticiones por segundo


if __name__ == "__main__":
    main()
