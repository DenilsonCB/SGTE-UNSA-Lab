import csv
import math
import statistics
import sys
from collections import defaultdict
from pathlib import Path


def cargar_datos(ruta_csv: Path):
    grupos = defaultdict(list)
    invariantes_ok = True
    total_filas = 0
    with ruta_csv.open("r", encoding="utf-8", newline="") as f:
        lector = csv.DictReader(f)
        for fila in lector:
            total_filas += 1
            n = int(fila["n_expedientes"])
            h = int(fila["hilos"])
            t_ms = float(fila["tiempo_us"]) / 1000.0
            if int(fila["invariante_ok"]) != 1:
                invariantes_ok = False
            grupos[(n, h)].append(t_ms)
    return grupos, total_filas, invariantes_ok


def imprimir_resumen(grupos, total_filas: int, invariantes_ok: bool):
    tamanos = sorted({n for n, _ in grupos.keys()})
    hilos_lista = sorted({h for _, h in grupos.keys()})

    print(f"Filas procesadas: {total_filas} | Invariantes: {'OK' if invariantes_ok else 'ERROR'}")
    print(f"{'N':>7} {'Hilos':>6} {'Media (ms)':>12} {'DE (ms)':>10} {'Speedup':>9} {'Eficiencia':>11}")
    print("-" * 62)

    resumen = {}
    for n in tamanos:
        t_seq = statistics.mean(grupos[(n, 1)])
        for h in hilos_lista:
            vals = grupos[(n, h)]
            media = statistics.mean(vals)
            de = statistics.stdev(vals) if len(vals) > 1 else 0.0
            speedup = t_seq / media if media > 0 else 0.0
            eficiencia = speedup / h if h > 0 else 0.0
            resumen[(n, h)] = (media, de, speedup, eficiencia)
            print(f"{n:>7} {h:>6} {media:>12.3f} {de:>10.3f} {speedup:>8.2f}x {eficiencia*100:>9.1f}%")
    return tamanos, hilos_lista, resumen


def generar_graficos(tamanos, hilos_lista, resumen, dir_salida: Path):
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("matplotlib no instalado; se omite generacion de graficos PNG.")
        return

    dir_salida.mkdir(parents=True, exist_ok=True)
    estilos = {
        1: {"color": "#000000", "linestyle": "-", "marker": "o", "label": "1 hilo (secuencial)"},
        2: {"color": "#4b5563", "linestyle": "--", "marker": "s", "label": "2 hilos"},
        4: {"color": "#111827", "linestyle": "-.", "marker": "^", "label": "4 hilos"},
    }

    # Grafico 1: Tiempo promedio vs N
    fig, ax = plt.subplots(figsize=(7.2, 4.2), dpi=300)
    for h in hilos_lista:
        medias = [resumen[(n, h)][0] for n in tamanos]
        des = [resumen[(n, h)][1] for n in tamanos]
        st = estilos.get(h, {"color": "#000000", "linestyle": ":", "marker": "d", "label": f"{h} hilos"})
        ax.errorbar(tamanos, medias, yerr=des, capsize=3, linewidth=1.6, markersize=5, **st)
    ax.set_title("Tiempo promedio de auditoria segun carga e hilos", fontsize=11, fontweight="bold")
    ax.set_xlabel("Cantidad de expedientes (N)", fontsize=9.5)
    ax.set_ylabel("Tiempo promedio (ms)", fontsize=9.5)
    ax.grid(True, linestyle=":", linewidth=0.6, color="#cbd5e1")
    ax.legend(frameon=True, facecolor="#ffffff", edgecolor="#94a3b8", fontsize=8.5)
    fig.tight_layout()
    fig.savefig(dir_salida / "grafico_tiempos_auditoria.png", dpi=300)
    plt.close(fig)

    # Grafico 2: Speedup vs N
    fig, ax = plt.subplots(figsize=(7.2, 4.2), dpi=300)
    for h in hilos_lista:
        if h == 1:
            continue
        speedups = [resumen[(n, h)][2] for n in tamanos]
        st = estilos.get(h, {"color": "#000000", "linestyle": "--", "marker": "s", "label": f"{h} hilos"})
        ax.plot(tamanos, speedups, linewidth=1.6, markersize=5, **st)
    ax.axhline(1.0, color="#9ca3af", linestyle=":", linewidth=1.0, label="Linea base (1.00x)")
    ax.set_title("Aceleracion (Speedup) respecto a ejecucion secuencial", fontsize=11, fontweight="bold")
    ax.set_xlabel("Cantidad de expedientes (N)", fontsize=9.5)
    ax.set_ylabel("Speedup (T1 / Th)", fontsize=9.5)
    ax.grid(True, linestyle=":", linewidth=0.6, color="#cbd5e1")
    ax.legend(frameon=True, facecolor="#ffffff", edgecolor="#94a3b8", fontsize=8.5)
    fig.tight_layout()
    fig.savefig(dir_salida / "grafico_speedup_auditoria.png", dpi=300)
    plt.close(fig)


def main():
    base = Path(__file__).resolve().parent
    ruta_csv = base / "datos" / "resultados_auditoria.csv"
    if not ruta_csv.exists():
        print(f"No existe el archivo de datos: {ruta_csv}", file=sys.stderr)
        sys.exit(1)

    grupos, total_filas, invariantes_ok = cargar_datos(ruta_csv)
    tamanos, hilos_lista, resumen = imprimir_resumen(grupos, total_filas, invariantes_ok)

    if len(sys.argv) > 1:
        generar_graficos(tamanos, hilos_lista, resumen, Path(sys.argv[1]))


if __name__ == "__main__":
    main()
