"""Experimentos de la Persona A.
E1: km del calendario en orden oficial frente al óptimo, en cada temporada.
E5: 2026 planificado (24 carreras) frente a 2026 disputado (23 carreras).
Ejecuta ./tsp y guarda los resultados en results/E1.csv y results/E5.csv."""
import csv
import subprocess
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
CALENDARIOS = RAIZ / "data" / "calendarios"
CABECERA = ["experimento", "temporada", "algoritmo", "modelo", "n", "km", "tiempo_ms", "ruta"]


def ejecutar(experimento, calendario, algoritmo):
    """Ejecuta ./tsp y devuelve su línea de salida como lista de campos."""
    salida = subprocess.run([str(RAIZ / "tsp"), str(calendario), algoritmo, "camino"],
                            capture_output=True, text=True, check=True).stdout.strip()
    fila = [experimento, calendario.stem] + salida.split(",")[2:]
    print(f"{experimento} {calendario.stem} {algoritmo}: {float(fila[5]):.1f} km "
          f"en {float(fila[6]) / 1000:.1f} s")
    return fila


def guardar(nombre, filas):
    (RAIZ / "results").mkdir(exist_ok=True)
    with open(RAIZ / "results" / nombre, "w", newline="", encoding="utf-8") as f:
        escritor = csv.writer(f, lineterminator="\n")
        escritor.writerow(CABECERA)
        escritor.writerows(filas)


def main():
    e1 = [ejecutar("E1", calendario, algoritmo)
          for calendario in sorted(CALENDARIOS.glob("20[0-9][0-9].csv"))
          for algoritmo in ("oficial", "bb")]
    guardar("E1.csv", e1)

    e5 = [ejecutar("E5", CALENDARIOS / nombre, algoritmo)
          for nombre in ("2026_planificado.csv", "2026.csv")
          for algoritmo in ("oficial", "bb")]
    guardar("E5.csv", e5)


if __name__ == "__main__":
    main()
