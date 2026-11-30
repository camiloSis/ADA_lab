from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

BASE = Path(__file__).resolve().parent
IMG = BASE / "img"
IMG.mkdir(parents=True, exist_ok=True)

plt.style.use("seaborn-v0_8-whitegrid")
plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "axes.titlesize": 12,
    "axes.labelsize": 10,
    "xtick.labelsize": 9,
    "ytick.labelsize": 9,
})

# Ejercicio 1: crecimiento de nodos con y sin poda.
n = np.arange(4, 11)
soluciones = np.array([2, 10, 4, 40, 92, 352, 724])
nodos = np.array([17, 54, 153, 552, 2057, 8394, 35539])
bruta = np.array([n[i] ** n[i] for i in range(len(n))])

fig, ax = plt.subplots(figsize=(7.2, 4.6))
ax.plot(n, bruta, "o--", color="#c44536", linewidth=1.8,
        markersize=5, label="Combinaciones $n^n$ sin poda")
ax.plot(n, nodos, "o-", color="#1f77b4", linewidth=2.2,
        markersize=6, label="Nodos explorados por backtracking")
ax.set_yscale("log")
ax.set_xticks(n)
ax.set_xlabel("Tamaño del tablero $n$")
ax.set_ylabel("Cantidad de casos/nodos (escala logarítmica)")
ax.legend(loc="upper left")
ax.grid(True, which="both", alpha=0.25)
ax.annotate("La brecha comienza a dominar", xy=(8, 2057), xytext=(6.2, 250),
            arrowprops=dict(arrowstyle="->", color="#555555", lw=1.0),
            fontsize=9, color="#555555")
fig.tight_layout()
fig.savefig(IMG / "e1.png", dpi=180, bbox_inches="tight")
plt.close(fig)

# Ejercicio 2: recorrido completo frente a la búsqueda de la primera solución.
primera = np.array([114, 2057])
labels = ["Primera solución", "Todas las soluciones"]
primera_tablero = [0, 4, 7, 5, 2, 6, 1, 3]

fig, axes = plt.subplots(1, 2, figsize=(8.2, 4.2))
ax = axes[0]
ax.imshow(np.zeros((8, 8)), cmap="gray_r", vmin=-1, vmax=1)
for fila in range(8):
    for col in range(8):
        if (fila + col) % 2 == 0:
            ax.add_patch(plt.Rectangle((col - 0.5, fila - 0.5), 1, 1,
                                       facecolor="#f1f1f1", edgecolor="none"))
for fila, col in enumerate(primera_tablero):
    ax.text(col, fila, "R", ha="center", va="center",
            fontsize=15, fontweight="bold", color="#9e2a2b")
ax.set_xlim(-0.5, 7.5)
ax.set_ylim(7.5, -0.5)
ax.set_xticks(range(8)); ax.set_yticks(range(8))
ax.set_xlabel("Columna")
ax.set_ylabel("Fila")
ax.set_title("Primera solución encontrada")
ax.set_aspect("equal")

ax = axes[1]
bars = ax.bar(labels, primera, color=["#2a9d8f", "#457b9d"], width=0.62)
ax.set_yscale("log")
ax.set_ylabel("Nodos explorados (escala logarítmica)")
ax.set_title("Nodos según el criterio de parada")
for bar, value in zip(bars, primera):
    ax.text(bar.get_x() + bar.get_width() / 2, value * 1.12,
            f"{value}", ha="center", va="bottom", fontweight="bold")
ax.grid(axis="y", alpha=0.25)

fig.tight_layout()
fig.savefig(IMG / "e2.png", dpi=180, bbox_inches="tight")
plt.close(fig)

# Ejercicio 3: variación de la poda en diez instancias aleatorias.
semillas = np.arange(1, 11)
nodos_semilla = np.array([55, 103, 71, 29, 73, 47, 41, 103, 41, 41])

fig, ax = plt.subplots(figsize=(7.2, 4.6))
bars = ax.bar(semillas, nodos_semilla, color="#577590", width=0.72)
ax.axhline(nodos_semilla.mean(), color="#f28482", linestyle="--", linewidth=1.8,
           label=f"Promedio observado: {nodos_semilla.mean():.0f}")
ax.axhline(nodos_semilla.max(), color="#c44536", linestyle=":", linewidth=1.5,
           label=f"Máximo observado: {nodos_semilla.max()}")
ax.set_xticks(semillas)
ax.set_xlabel("Semilla de generación")
ax.set_ylabel("Nodos explorados por Branch and Bound")
ax.legend(loc="upper right")
ax.grid(axis="y", alpha=0.25)
for bar, value in zip(bars, nodos_semilla):
    ax.text(bar.get_x() + bar.get_width() / 2, value + 2,
            str(value), ha="center", va="bottom", fontsize=8)
fig.tight_layout()
fig.savefig(IMG / "e3.png", dpi=180, bbox_inches="tight")
plt.close(fig)

# Ejercicio 4: nodos y tiempo de los tres métodos.
metodos = ["B&B con cota", "Backtracking sin cota", "Poda por capacidad"]
nodos_m4 = np.array([61, 8191, 6433])
tiempos_m4 = np.array([2.821, 168.125, 124.819])
colores = ["#2a9d8f", "#e76f51", "#f4a261"]

fig, axes = plt.subplots(1, 2, figsize=(9.0, 4.5))
ax = axes[0]
bars = ax.barh(metodos, nodos_m4, color=colores)
ax.set_xscale("log")
ax.set_xlabel("Nodos explorados (escala logarítmica)")
ax.set_title("Trabajo realizado")
ax.invert_yaxis()
for bar, value in zip(bars, nodos_m4):
    ax.text(value * 1.08, bar.get_y() + bar.get_height() / 2,
            f"{value}", va="center", fontsize=9)

ax = axes[1]
bars = ax.barh(metodos, tiempos_m4, color=colores)
ax.set_xscale("log")
ax.set_xlabel("Tiempo medio por ejecución (µs, escala logarítmica)")
ax.set_title("Costo de ejecución")
ax.invert_yaxis()
for bar, value in zip(bars, tiempos_m4):
    ax.text(value * 1.08, bar.get_y() + bar.get_height() / 2,
            f"{value:.1f}", va="center", fontsize=9)

for ax in axes:
    ax.grid(axis="x", alpha=0.25)
fig.tight_layout()
fig.savefig(IMG / "e4.png", dpi=180, bbox_inches="tight")
plt.close(fig)

# Ejercicio 5: reducción de nodos sin poda y con poda.
casos = ["Objetivo 40", "Objetivo 100", "Objetivo 600", "Pares/55"]
sin_poda = np.array([3968, 247, 8191, 8191])
con_poda = np.array([36, 15, 1, 671])

x = np.arange(len(casos))
width = 0.38
fig, ax = plt.subplots(figsize=(8.0, 4.8))
ax.bar(x - width / 2, sin_poda, width, color="#457b9d", label="Sin poda")
ax.bar(x + width / 2, con_poda, width, color="#e76f51", label="Con poda")
ax.set_yscale("symlog", linthresh=10)
ax.set_xticks(x)
ax.set_xticklabels(casos)
ax.set_ylabel("Nodos explorados (escala logarítmica)")
ax.legend()
ax.grid(axis="y", which="both", alpha=0.25)
for i, (a, b) in enumerate(zip(sin_poda, con_poda)):
    ax.text(i - width / 2, a + 70, f"{a}", ha="center", va="bottom", fontsize=8)
    ax.text(i + width / 2, b + (10 if b > 1 else 0.5), f"{b}",
            ha="center", va="bottom", fontsize=8)
fig.tight_layout()
fig.savefig(IMG / "e5.png", dpi=180, bbox_inches="tight")
plt.close(fig)

print("Gráficos generados en:", IMG)
