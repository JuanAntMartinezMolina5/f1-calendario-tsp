"""Experimentos E2, E3 y E4. Todas las rutas y medidas se obtienen de ./tsp."""
import argparse
import csv
import math
import random
import statistics
import subprocess
import tempfile
from pathlib import Path

RAIZ = Path(__file__).resolve().parents[1]
DATOS = RAIZ / "data/calendarios"
RESULTADOS = RAIZ / "results"
LIMITE = 600
REPETICIONES = 5
TAMANOS = range(8, 25, 2)
METODOS = ("bb", "hk", "nn", "2opt", "aprox")
TEMPORADAS = range(2015, 2027)


def leer_csv(ruta):
    with ruta.open(encoding="utf-8-sig", newline="") as fichero:
        return list(csv.DictReader(fichero))


def escribir(ruta, filas):
    """Sustituye el CSV completo solo si se han escrito todas sus filas."""
    ruta.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(mode="w", dir=ruta.parent, delete=False,
                                     newline="", encoding="utf-8") as salida:
        tabla = csv.DictWriter(salida, fieldnames=list(filas[0]), lineterminator="\n")
        tabla.writeheader()
        tabla.writerows(filas)
    Path(salida.name).replace(ruta)


def ejecutar(ruta, algoritmo):
    orden = [str(RAIZ / "tsp"), str(ruta), algoritmo, "camino"]
    proceso = subprocess.run(orden, capture_output=True, text=True, timeout=LIMITE)
    if proceso.returncode:
        raise RuntimeError(f"{algoritmo} en {ruta}: {proceso.stderr.strip()}")
    cabecera, temporada, nombre, modelo, n, km, ms, indices = next(
        csv.reader([proceso.stdout.strip()]))
    camino = list(map(int, indices.split("-")))
    if (nombre != algoritmo or modelo != "camino" or sorted(camino) != list(range(int(n)))
            or camino[0] != 0 or camino[-1] != int(n) - 1 or len(leer_csv(ruta)) != int(n)):
        raise ValueError(f"Camino incorrecto: {proceso.stdout}")
    if not math.isfinite(float(km)) or not math.isfinite(float(ms)) or float(ms) < 0:
        raise ValueError("Coste o tiempo inválido")
    return {"algoritmo": nombre, "n": int(n), "km": float(km),
            "tiempo_ms": float(ms), "ruta": indices}


def medir(ruta, algoritmos):
    muestras = {a: [] for a in algoritmos}
    for _ in range(REPETICIONES):
        for a in algoritmos:
            muestras[a].append(ejecutar(ruta, a))
    filas = []
    for a, registros in muestras.items():
        fila = registros[0].copy()
        if any((v["km"], v["ruta"]) != (fila["km"], fila["ruta"]) for v in registros):
            raise ValueError(f"{a}: la solución varía entre repeticiones")
        fila["tiempo_ms"] = statistics.median(v["tiempo_ms"] for v in registros)
        for i, v in enumerate(registros, 1):
            fila[f"ms_{i}"] = v["tiempo_ms"]
        filas.append(fila)
    return filas


def e2():
    filas = medir(DATOS / "2026.csv", ("oficial", "nn", "2opt", "aprox", "bb", "hk"))
    optimo = filas[-2]["km"]
    if optimo != filas[-1]["km"]:
        raise ValueError("E2: los métodos exactos difieren")
    for f in filas:
        f["exceso_km"] = round(f["km"] - optimo, 1)
        f["exceso_pct"] = round(100 * (f["km"] / optimo - 1), 4)
    escribir(RESULTADOS / "E2.csv", filas)
    print("E2 listo. Óptimo de 2026:", optimo, "km", flush=True)


def e3():
    # El orden de primera aparición es estable (año y ronda crecientes).
    por_id = {}
    for anio in TEMPORADAS:
        for fila in leer_csv(DATOS / f"{anio}.csv"):
            por_id.setdefault(fila["circuit_id"], fila)
    if len(por_id) != 33:
        raise ValueError(f"Se esperaban 33 sedes distintas, hay {len(por_id)}")
    azar = random.Random(42)
    filas, resumen = [], []
    with tempfile.TemporaryDirectory() as directorio:
        ruta = Path(directorio) / "subconjunto.csv"
        for n in TAMANOS:
            tiempos = {a: [] for a in METODOS}
            for muestra in range(1, 6):
                sedes = azar.sample(list(por_id.values()), n)
                escribir(ruta, [dict(sede, ronda=i) for i, sede in enumerate(sedes, 1)])
                caso = {"n": n, "muestra": muestra, "ids": "|".join(s["circuit_id"] for s in sedes)}
                solucion = {}
                for a in METODOS:
                    try:
                        f = ejecutar(ruta, a)
                    except subprocess.TimeoutExpired:
                        filas.append({**caso, "algoritmo": a, "km": "", "tiempo_ms": "",
                                      "ruta": "", "estado": "no termina"})
                        continue
                    tiempos[a].append(f["tiempo_ms"])
                    solucion[a] = f["km"]
                    filas.append({**caso, **f, "estado": "ok"})
                if "bb" in solucion and "hk" in solucion and solucion["bb"] != solucion["hk"]:
                    raise ValueError(f"E3: discrepancia de métodos exactos en {n}/{muestra}")
                if "hk" in solucion and min(solucion.values()) < solucion["hk"]:
                    raise ValueError("E3: se ha encontrado una ruta mejor que el óptimo")
            for a, valores in tiempos.items():
                resumen.append({"n": n, "algoritmo": a, "completadas": len(valores),
                                "no_termina": 5 - len(valores),
                                "mediana_ms": statistics.median(valores) if valores else "",
                                "min_ms": min(valores, default=""), "max_ms": max(valores, default="")})
            print(f"E3, {n} circuitos: {sum(map(len, tiempos.values()))}/25 ejecuciones", flush=True)
    escribir(RESULTADOS / "E3.csv", filas)
    escribir(RESULTADOS / "E3_resumen.csv", resumen)


def e4():
    datos = leer_csv(DATOS / "2026.csv")
    filas = medir(DATOS / "2026.csv", ("bb", "bbr2", "bbr3", "bbr4"))
    etiquetas = ["Extremos fijos", "Mónaco en su ronda", "Europa seguida", "Oriente Medio fuera de verano"]
    anterior = filas[0]["km"]
    for nivel, fila in enumerate(filas, 1):
        if fila["km"] < anterior:
            raise ValueError("Añadir restricciones no puede reducir el óptimo")
        fila["nivel"] = nivel
        fila["regla_nueva"] = etiquetas[nivel - 1]
        fila["incremento_km"] = round(fila["km"] - anterior, 1)
        fila["incremento_acumulado_km"] = round(fila["km"] - filas[0]["km"], 1)
        anterior = fila["km"]
    escribir(RESULTADOS / "E4.csv", filas)
    ordenes = [list(map(int, f["ruta"].split("-"))) for f in filas]
    huecos = []
    for i, carrera in enumerate(datos):
        fila = {"ronda": i + 1, "fecha_hueco": carrera["fecha"], "oficial": carrera["circuit_id"]}
        for nivel, orden in enumerate(ordenes, 1):
            fila[f"nivel_{nivel}"] = datos[orden[i]]["circuit_id"]
        huecos.append(fila)
    escribir(RESULTADOS / "E4_huecos.csv", huecos)
    print("E4 listo. Costes por nivel:", [f["km"] for f in filas], flush=True)


if __name__ == "__main__":
    opciones = {"E2": e2, "E3": e3, "E4": e4}
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--solo", choices=opciones)
    solo = parser.parse_args().solo
    for nombre, experimento in opciones.items():
        if solo is None or solo == nombre:
            experimento()
