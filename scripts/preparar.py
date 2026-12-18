"""Convierte cada data/raw/<año>.json en data/calendarios/<año>.csv con el
formato acordado: ronda,circuit_id,nombre,pais,lat,lon,fecha."""
import csv
import json
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
ENTRADA = RAIZ / "data" / "raw"
SALIDA = RAIZ / "data" / "calendarios"


def limpiar(texto):
    # El lector de C++ separa los campos por comas: ningún campo puede llevar una.
    return texto.replace(",", " ").strip()


def main():
    SALIDA.mkdir(parents=True, exist_ok=True)
    for fichero in sorted(ENTRADA.glob("*.json")):
        datos = json.loads(fichero.read_text(encoding="utf-8"))
        carreras = sorted(datos["MRData"]["RaceTable"]["Races"], key=lambda c: int(c["round"]))
        destino = SALIDA / f"{fichero.stem}.csv"
        with destino.open("w", newline="", encoding="utf-8") as f:
            escritor = csv.writer(f, lineterminator="\n")
            escritor.writerow(["ronda", "circuit_id", "nombre", "pais", "lat", "lon", "fecha"])
            for carrera in carreras:
                circuito = carrera["Circuit"]
                lugar = circuito["Location"]
                escritor.writerow([carrera["round"], circuito["circuitId"], limpiar(circuito["circuitName"]),
                                   limpiar(lugar["country"]), lugar["lat"], lugar["long"], carrera["date"]])
        print(f"{destino.name}: {len(carreras)} carreras")


if __name__ == "__main__":
    main()
