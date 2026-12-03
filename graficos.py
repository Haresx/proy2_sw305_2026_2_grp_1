#!/usr/bin/env python3
"""
graficos.py : genera las figuras del informe a partir del CSV del benchmark.

Uso:   python3 graficos.py [resultados.csv] [carpeta_salida]
Requiere: matplotlib y numpy  (pip install matplotlib numpy)

Figuras generadas (PNG, 200 dpi):
  fig1_lcs_recursion.png     LCS: recursión pura vs memoization vs tabulation (semilog)
  fig2_lcs_escalamiento.png  LCS: memoization, tabulation y dos filas (log-log, referencia c*n^2)
  fig3_mochila_recursion.png Mochila: recursión pura vs memoization vs tabulation (semilog)
  fig4_mochila_escalamiento.png Mochila: memoization, tabulation 2D y 1D (log-log, referencia c*n^2)
  fig5_memoria.png           Memoria de la tabla: completa vs optimizada
  fig6_mochila_capacidad.png Mochila 1D: tiempo vs W (pseudo-polinomial)
Además imprime por consola las razones al duplicar la entrada y el cociente T/n^2 (o T/W).
"""
import csv, os, sys
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import NullFormatter, ScalarFormatter

CSV = sys.argv[1] if len(sys.argv) > 1 else "resultados.csv"
OUT = sys.argv[2] if len(sys.argv) > 2 else "graficos"
os.makedirs(OUT, exist_ok=True)

plt.rcParams.update({"font.family": "DejaVu Serif", "font.size": 9, "axes.grid": True, "grid.alpha": 0.3})
COL = {"rec": "#b22222", "memo": "#1f5fa8", "tab": "#2e8b57", "opt": "#e08a00"}

# ---- lectura: datos[(exp, algoritmo)] = lista ordenada de (n, m_o_W, tiempo_ms, resultado, memoria_bytes)
datos = defaultdict(list)
with open(CSV, newline="", encoding="utf-8") as fh:
    for r in csv.DictReader(fh):
        datos[(r["exp"], r["algoritmo"])].append(
            (int(r["n"]), int(r["m_o_W"]), float(r["tiempo_ms"]), int(r["resultado"]), int(r["memoria_bytes"])))
for k in datos:
    datos[k].sort()

def serie(exp, alg):
    return datos.get((exp, alg), [])

def guardar(nombre):
    plt.tight_layout()
    ruta = os.path.join(OUT, nombre)
    plt.savefig(ruta, dpi=200)
    plt.close()
    print("  ->", ruta)

def ejes_log_limpios(ax, xs):
    ax.xaxis.set_minor_formatter(NullFormatter())
    ax.set_xticks(xs)
    ax.get_xaxis().set_major_formatter(ScalarFormatter())

def comparar(exp, algs, escala, xlabel, archivo, xi=0, referencia=None, ref_base=None):
    """algs: lista de (clave_algoritmo, etiqueta, color, marcador)."""
    plt.figure(figsize=(5.2, 3.4))
    hay = False
    for alg, et, col, mk in algs:
        s = serie(exp, alg)
        if not s:
            continue
        hay = True
        x = [p[xi] for p in s]; y = [p[2] for p in s]
        (plt.semilogy if escala == "semilog" else plt.loglog)(x, y, marker=mk, color=col, label=et)
    if not hay:
        plt.close(); print(f"  (sin datos para {archivo})"); return
    if referencia and ref_base:
        sb = serie(exp, ref_base)
        if sb:
            x0, t0 = sb[-1][xi], sb[-1][2]
            xs = np.array([p[xi] for p in serie(exp, algs[-1][0]) or sb], float)
            plt.loglog(xs, t0 * (xs / x0) ** 2, "k:", label=referencia)
            if escala == "loglog":
                ejes_log_limpios(plt.gca(), [int(v) for v in xs])
    plt.xlabel(xlabel); plt.ylabel("Tiempo (ms)" + (", escala log." if escala == "semilog" else ""))
    plt.legend(fontsize=8)
    guardar(archivo)

print("Generando figuras desde", CSV)
comparar("E1", [("LCS_recursivo", "Recursión pura", COL["rec"], "o"), ("LCS_memo", "Memoization", COL["memo"], "s"),
                ("LCS_tab", "Tabulation", COL["tab"], "^")], "semilog", "Longitud n = m de las cadenas", "fig1_lcs_recursion.png")
comparar("E2", [("LCS_memo", "Memoization", COL["memo"], "s"), ("LCS_tab", "Tabulation (tabla completa)", COL["tab"], "^"),
                ("LCS_2filas", "Tabulation, 2 filas", COL["opt"], "D")], "loglog", "Longitud n = m de las cadenas",
         "fig2_lcs_escalamiento.png", referencia="Referencia c·n² (ajustada a tabulation)", ref_base="LCS_tab")
comparar("E4", [("Mochila_recursivo", "Recursión pura", COL["rec"], "o"), ("Mochila_memo", "Memoization", COL["memo"], "s"),
                ("Mochila_tab", "Tabulation", COL["tab"], "^")], "semilog", "Número de ítems n (W = 10n)", "fig3_mochila_recursion.png")
comparar("E5", [("Mochila_memo", "Memoization", COL["memo"], "s"), ("Mochila_tab", "Tabulation 2D", COL["tab"], "^"),
                ("Mochila_1D", "Tabulation 1D", COL["opt"], "D")], "loglog", "Número de ítems n (W = 10n)",
         "fig4_mochila_escalamiento.png", referencia="Referencia c·n² (nW = 10n²)", ref_base="Mochila_tab")

# ---- Figura 5: memoria
fig, ax = plt.subplots(1, 2, figsize=(6.6, 3.1))
for a, (exp, pares, titulo, xl) in zip(ax, [
        ("E2", [("LCS_tab", "Tabla completa", COL["tab"], "^"), ("LCS_2filas", "2 filas", COL["opt"], "D")], "LCS", "n = m"),
        ("E5", [("Mochila_tab", "Tabla 2D", COL["tab"], "^"), ("Mochila_1D", "Arreglo 1D", COL["opt"], "D")], "Mochila 0/1 (W = 10n)", "n")]):
    for alg, et, col, mk in pares:
        s = serie(exp, alg)
        if s:
            a.loglog([p[0] for p in s], [p[4] / 1024 for p in s], marker=mk, color=col, label=et)
    a.set_title(titulo, fontsize=9); a.set_xlabel(xl); a.legend(fontsize=8)
    a.xaxis.set_minor_formatter(NullFormatter())
ax[0].set_ylabel("Memoria de la tabla (KiB)")
guardar("fig5_memoria.png")

# ---- Figura 6: mochila vs W
s = serie("E6", "Mochila_1D")
if s:
    plt.figure(figsize=(5.2, 3.0))
    plt.plot([p[1] for p in s], [p[2] for p in s], marker="D", color=COL["opt"])
    plt.xlabel("Capacidad W (n = 500 fijo)"); plt.ylabel("Tiempo (ms)")
    guardar("fig6_mochila_capacidad.png")

# ---- Resumen numérico para la sección de discusión
print("\nRazones al duplicar la entrada (esperado ≈ 4 en Θ(nm) con n=m, ≈ 2 en Θ(W)) y cociente T/n² o T/W:")
for (exp, alg), s in sorted(datos.items()):
    if exp in ("E2", "E5", "E6") and len(s) > 1:
        xi = 1 if exp == "E6" else 0
        raz = [round(s[i + 1][2] / s[i][2], 2) for i in range(len(s) - 1)]
        cons = [round(p[2] / (p[xi] if exp == "E6" else p[0] ** 2) * 1e6, 3) for p in s]
        print(f"  {exp} {alg:14s} razones {raz}   T/{'W' if exp=='E6' else 'n²'} (×1e-6 ms) {cons}")
