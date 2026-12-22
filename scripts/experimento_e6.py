"""Experimento E6 (Juan Antonio): modelo camino frente a modelo ciclo.
¿Cambia la conclusión si la temporada vuelve al circuito de salida?
Ejecuta ./tsp con el orden oficial y el óptimo en los dos modelos, guarda
results/E6.csv, dibuja figures/E6_ahorro.png y escribe la tabla para la memoria."""
import csv
import subprocess
from pathlib import Path

import matplotlib
matplotlib.use("Agg")  # sin ventana: solo guarda ficheros
import matplotlib.pyplot as plt

RAIZ = Path(__file__).resolve().parent.parent
CALENDARIOS = RAIZ / "data" / "calendarios"
CABECERA = ["experimento", "temporada", "algoritmo", "modelo", "n", "km", "tiempo_ms", "ruta"]
AZUL, NARANJA = "#257de0", "#f47230"   # modelo camino, modelo ciclo
TEXTO, TEXTO_SUAVE, REJILLA = "#1f1f1f", "#6b6b6b", "#e6e6e6"


def ejecutar(calendario, algoritmo, modelo):
    """Ejecuta ./tsp y devuelve su línea de salida como lista de campos."""
    salida = subprocess.run([str(RAIZ / "tsp"), str(calendario), algoritmo, modelo],
                            capture_output=True, text=True, check=True).stdout.strip()
    fila = ["E6", calendario.stem] + salida.split(",")[2:]
    print(f"E6 {calendario.stem} {algoritmo} {modelo}: {float(fila[5]):.1f} km "
          f"en {float(fila[6]) / 1000:.1f} s")
    return fila


def guardar(filas):
    (RAIZ / "results").mkdir(exist_ok=True)
    with open(RAIZ / "results" / "E6.csv", "w", newline="", encoding="utf-8") as f:
        escritor = csv.writer(f, lineterminator="\n")
        escritor.writerow(CABECERA)
        escritor.writerows(filas)


def ahorro(km, temporada, modelo):
    oficial, optimo = km[(temporada, "oficial", modelo)], km[(temporada, "bb", modelo)]
    return 100 * (oficial - optimo) / oficial


def estilo(ax):
    ax.spines[["top", "right"]].set_visible(False)
    ax.spines[["left", "bottom"]].set_color(REJILLA)
    ax.grid(axis="y", color=REJILLA, linewidth=0.8)
    ax.set_axisbelow(True)
    ax.tick_params(colors=TEXTO_SUAVE, labelsize=9)


def grafica(km, temporadas):
    x = range(len(temporadas))
    ancho = 0.38
    camino = [ahorro(km, t, "camino") for t in temporadas]
    ciclo = [ahorro(km, t, "ciclo") for t in temporadas]

    fig, ax = plt.subplots(figsize=(9, 3.8), dpi=150)
    ax.bar([i - ancho / 2 - 0.01 for i in x], camino, ancho, color=AZUL,
           label="Camino (de la primera a la última carrera)")
    ax.bar([i + ancho / 2 + 0.01 for i in x], ciclo, ancho, color=NARANJA,
           label="Ciclo (vuelta a la primera carrera)")
    ax.set_xticks(list(x), temporadas)
    ax.set_ylabel("% de km que se ahorrarían", color=TEXTO_SUAVE, fontsize=9)
    ax.set_title("Ahorro del orden óptimo según el modelo, por temporada",
                 loc="left", color=TEXTO, fontsize=11, pad=26)
    ax.legend(frameon=False, loc="lower left", bbox_to_anchor=(0, 1.0), fontsize=9, ncol=2,
              borderaxespad=0.2, handlelength=1.2)
    estilo(ax)
    fig.tight_layout()
    (RAIZ / "figures").mkdir(exist_ok=True)
    fig.savefig(RAIZ / "figures" / "E6_ahorro.png")
    plt.close(fig)


def main():
    calendarios = sorted(CALENDARIOS.glob("20[0-9][0-9].csv")) + [CALENDARIOS / "2026_planificado.csv"]
    filas = [ejecutar(calendario, algoritmo, modelo)
             for calendario in calendarios
             for modelo in ("camino", "ciclo")
             for algoritmo in ("oficial", "bb")]
    guardar(filas)

    km = {(f[1], f[2], f[3]): float(f[5]) for f in filas}
    temporadas = [c.stem for c in calendarios if c.stem != "2026_planificado"]
    grafica(km, temporadas)

    print("\nE6: calendario | oficial camino | óptimo camino | ahorro camino (%) | "
          "oficial ciclo | óptimo ciclo | ahorro ciclo (%) | vuelta oficial (km)")
    for t in [c.stem for c in calendarios]:
        vuelta = km[(t, "oficial", "ciclo")] - km[(t, "oficial", "camino")]
        print(f"{t} | {km[(t, 'oficial', 'camino')]:.1f} | {km[(t, 'bb', 'camino')]:.1f} | "
              f"{ahorro(km, t, 'camino'):.1f} | {km[(t, 'oficial', 'ciclo')]:.1f} | "
              f"{km[(t, 'bb', 'ciclo')]:.1f} | {ahorro(km, t, 'ciclo'):.1f} | {vuelta:.1f}")


if __name__ == "__main__":
    main()
