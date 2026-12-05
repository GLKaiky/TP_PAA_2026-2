import os
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("report/figures", exist_ok=True)
df = pd.read_csv("../data/results.csv")

# Média das execuções por tipo e N
agg = df.groupby(["type", "N"], as_index=False).mean(numeric_only=True)

def plot_metric(bt_col, bb_col, ylabel, filename):
    fig, axes = plt.subplots(1, 2, figsize=(10, 4), sharey=True)
    titles = {"aleatoria": "Instâncias Aleatórias", "correlacionada": "Instâncias Correlacionadas"}

    for ax, cenario in zip(axes, ["aleatoria", "correlacionada"]):
        sub = agg[agg["type"] == cenario]
        ax.plot(sub["N"], sub[bt_col], marker="o", linewidth=2, label="Backtracking")
        ax.plot(sub["N"], sub[bb_col], marker="s", linewidth=2, label="Branch-and-Bound")
        ax.set_title(titles[cenario], fontsize=11)
        ax.set_xlabel("Número de caixas (N)")
        ax.set_yscale("log")
        ax.grid(True, which="both", linestyle="--", alpha=0.5)
        ax.legend()

    axes[0].set_ylabel(ylabel)
    plt.tight_layout()
    plt.savefig(f"report/figures/{filename}", bbox_inches="tight")
    plt.close()

plot_metric("bt_time_ms", "bb_time_ms", "Tempo médio (ms) [escala log]", "tempo_execucao.pdf")
plot_metric("bt_visited", "bb_visited", "Nós visitados (média) [escala log]", "nos_visitados.pdf")

print("Gráficos gerados em report/figures/!")