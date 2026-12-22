"""Figuras reproducibles de calidad, tiempo y coste de las restricciones."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter
from experimentos_e2_e4 import RAIZ, RESULTADOS, leer_csv, METODOS

FIGURAS = RAIZ / "figures"
AZUL, NARANJA, VERDE, MORADO, GRIS = "#257de0", "#f47230", "#008073", "#8053ad", "#526983"
TINTA = "#112c49"
COLORES = [AZUL, NARANJA, VERDE, MORADO, GRIS]
NOMBRES = {"oficial": "Orden oficial", "bb": "Ramificación y poda", "hk": "Held-Karp",
           "nn": "Vecino más cercano", "2opt": "Vecino + 2-opt", "aprox": "Preorden de Prim"}
plt.rcParams.update({"figure.facecolor": "white", "axes.facecolor": "white",
    "font.size": 10, "text.color": TINTA, "axes.labelcolor": TINTA,
    "xtick.color": GRIS, "ytick.color": TINTA, "axes.spines.top": False,
    "axes.spines.right": False, "axes.spines.left": False, "axes.edgecolor": "#c5d3e2",
    "xtick.major.size": 0, "ytick.major.size": 0, "axes.axisbelow": True,
    "grid.color": "#dfe7ef", "grid.linewidth": .8, "legend.frameon": False})


def es(num, cifras=1):
    return f"{num:,.{cifras}f}".translate(str.maketrans(",.", ".,"))


def guardar(fig, nombre):
    FIGURAS.mkdir(exist_ok=True, parents=True)
    fig.savefig(FIGURAS / nombre, dpi=215, bbox_inches="tight", pad_inches=.12)
    plt.close(fig)


def barras(experimento, titulo, etiquetas=None):
    filas = leer_csv(RESULTADOS / f"{experimento}.csv")
    valores = [float(f["km"]) for f in filas]
    if etiquetas is None:
        etiquetas = [NOMBRES[f["algoritmo"]] for f in filas]
    fig, ax = plt.subplots(figsize=(9, .42 * len(filas) + 1.1))
    colores = [GRIS, AZUL, AZUL, AZUL, VERDE, VERDE] if experimento == "E2" else [AZUL] + [NARANJA]*3
    ax.barh(etiquetas, valores, height=.60, color=colores)
    ax.invert_yaxis()
    ax.set_xlim(0, max(valores)*1.155)
    ax.xaxis.set_major_formatter(FuncFormatter(lambda x, _: es(x, 0)))
    ax.set_xlabel("Distancia del camino (km)", labelpad=5)
    ax.set_title(titulo, loc="left", fontweight="bold", pad=10)
    ax.grid(axis="x")
    for i, valor in enumerate(valores):
        ax.text(valor + .012*max(valores), i, es(valor), va="center", weight="bold", size=10)
    guardar(fig, f"{experimento}.png")


def tiempos():
    resumen = leer_csv(RESULTADOS / "E3_resumen.csv")
    fig, ax = plt.subplots(figsize=(9.3, 4.7))
    marcas = ["o", "s", "^", "D", "X"]
    for a, color, marca in zip(METODOS, COLORES, marcas):
        filas = [r for r in resumen if r["algoritmo"] == a]
        x = [int(f["n"]) for f in filas]
        y = [float(f["mediana_ms"]) if f["mediana_ms"] else float("nan") for f in filas]
        ax.plot(x, y, marker=marca, color=color, label=NOMBRES[a], lw=2, ms=5)
    ax.set_xticks(x)
    ax.set_yscale("log")
    ax.grid(axis="y")
    ax.set_xlabel("Número de circuitos", labelpad=6)
    ax.set_ylabel("Mediana del tiempo (ms, escala logarítmica)", labelpad=7)
    ax.set_title("Tiempo de cálculo en cinco muestras por tamaño", loc="left", fontweight="bold", pad=10)
    ax.legend(loc="upper left", ncol=2, fontsize=9, columnspacing=1.2)
    guardar(fig, "E3.png")


if __name__ == "__main__":
    barras("E2", "Seis métodos para las 23 carreras de 2026")
    tiempos()
    barras("E4", "Coste mínimo al acumular las restricciones",
            ["1   Extremos fijos", "2   + Mónaco fijo", "3   + Europa seguida", "4   + Regla de verano"])
