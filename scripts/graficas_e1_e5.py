"""Gráficas y tablas de los experimentos E1 y E5 (Juan Antonio).
Lee results/E1.csv y results/E5.csv y guarda las figuras en figures/."""
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")  # sin ventana: solo guarda ficheros
import matplotlib.pyplot as plt

RAIZ = Path(__file__).resolve().parent.parent
AZUL, NARANJA = "#257de0", "#f47230"   # orden oficial, óptimo
TEXTO, TEXTO_SUAVE, REJILLA = "#1f1f1f", "#6b6b6b", "#e6e6e6"


def leer(nombre):
    with open(RAIZ / "results" / nombre, encoding="utf-8") as f:
        return list(csv.DictReader(f))


def km_por(filas):
    """{(temporada, algoritmo): km}"""
    return {(f["temporada"], f["algoritmo"]): float(f["km"]) for f in filas}


def estilo(ax):
    ax.spines[["top", "right"]].set_visible(False)
    ax.spines[["left", "bottom"]].set_color(REJILLA)
    ax.grid(axis="y", color=REJILLA, linewidth=0.8)
    ax.set_axisbelow(True)
    ax.tick_params(colors=TEXTO_SUAVE, labelsize=9)


def grafica_e1():
    km = km_por(leer("E1.csv"))
    temporadas = sorted({t for t, _ in km})
    oficial = [km[(t, "oficial")] / 1000 for t in temporadas]
    optimo = [km[(t, "bb")] / 1000 for t in temporadas]
    x = range(len(temporadas))
    ancho = 0.38

    fig, ax = plt.subplots(figsize=(9, 4.2), dpi=150)
    ax.bar([i - ancho / 2 - 0.01 for i in x], oficial, ancho, color=AZUL, label="Orden oficial")
    ax.bar([i + ancho / 2 + 0.01 for i in x], optimo, ancho, color=NARANJA, label="Orden óptimo")
    ax.set_xticks(list(x), temporadas)
    ax.set_ylabel("Miles de km por temporada", color=TEXTO_SUAVE, fontsize=9)
    ax.set_title("Km recorridos por la F1: calendario oficial frente al óptimo",
                 loc="left", color=TEXTO, fontsize=11, pad=26)
    ax.legend(frameon=False, loc="lower left", bbox_to_anchor=(0, 1.0), fontsize=9, ncol=2,
              borderaxespad=0.2, handlelength=1.2)
    estilo(ax)
    fig.tight_layout()
    fig.savefig(RAIZ / "figures" / "E1_km.png")
    plt.close(fig)

    ahorro = [100 * (o - p) / o for o, p in zip(oficial, optimo)]
    fig, ax = plt.subplots(figsize=(9, 3.6), dpi=150)
    ax.bar(list(x), ahorro, 0.6, color=AZUL)
    ax.set_xticks(list(x), temporadas)
    ax.set_ylabel("% de km que se ahorrarían", color=TEXTO_SUAVE, fontsize=9)
    ax.set_title("Ahorro posible con el orden óptimo, por temporada",
                 loc="left", color=TEXTO, fontsize=11)
    estilo(ax)
    fig.tight_layout()
    fig.savefig(RAIZ / "figures" / "E1_ahorro.png")
    plt.close(fig)

    print("E1: temporada | oficial (km) | óptimo (km) | ahorro (%)")
    for t, o, p, a in zip(temporadas, oficial, optimo, ahorro):
        print(f"{t} | {o * 1000:.1f} | {p * 1000:.1f} | {a:.1f}")


def tabla_e5():
    km = km_por(leer("E5.csv"))
    print("\nE5: calendario | oficial (km) | óptimo (km) | ahorro (%)")
    for t in ("2026_planificado", "2026"):
        o, p = km[(t, "oficial")], km[(t, "bb")]
        print(f"{t} | {o:.1f} | {p:.1f} | {100 * (o - p) / o:.1f}")


if __name__ == "__main__":
    (RAIZ / "figures").mkdir(exist_ok=True)
    grafica_e1()
    tabla_e5()
