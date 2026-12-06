"""!
@file    plot_graphs.py
@brief   Generates vector PDF figures from the 0/1 Knapsack benchmark CSV files.
@details Reads benchmark outputs from data/ (results.csv, capacity_results.csv, and
         bb_scale.csv), computes summary statistics, exports publication-ready PDF plots
         to report/figures/, and prints a mean +/- standard deviation summary table.
"""

import os
import pandas as pd
import matplotlib.pyplot as plt

# Ensure the output directory for report figures exists
os.makedirs("report/figures", exist_ok=True)

# ---------------------------------------------------------
# 1. BT vs BB (N = 10..30) -> tempo_execucao.pdf e nos_visitados.pdf
# ---------------------------------------------------------
df = pd.read_csv("data/results.csv")
agg = df.groupby(["type", "N"], as_index=False).agg(
    bt_time_mean=("bt_time_ms", "mean"),
    bt_time_std=("bt_time_ms", "std"),
    bb_time_mean=("bb_time_ms", "mean"),
    bb_time_std=("bb_time_ms", "std"),
    bt_vis_mean=("bt_visited", "mean"),
    bb_vis_mean=("bb_visited", "mean"),
)

def plot_bt_vs_bb(bt_col, bb_col, ylabel, filename):

    """!
    @brief Plots a side-by-side log-scale comparison between Backtracking and Branch-and-Bound.
    @param bt_col   Aggregated column name for the Backtracking metric.
    @param bb_col   Aggregated column name for the Branch-and-Bound metric.
    @param ylabel   Label displayed on the shared Y-axis.
    @param filename Output PDF filename saved under report/figures/.
    """

    fig, axes = plt.subplots(1, 2, figsize=(10, 4), sharey=True)
    titles = {
        "aleatoria": "Instâncias Aleatórias",
        "correlacionada": "Instâncias Correlacionadas",
    }

    for ax, cenario in zip(axes, ["aleatoria", "correlacionada"]):
        sub = agg[agg["type"] == cenario]
        ax.plot(sub["N"], sub[bt_col], marker="o", linewidth=2, label="Backtracking")
        ax.plot(sub["N"], sub[bb_col], marker="s", linewidth=2, label="Branch-and-Bound")
        ax.set_title(titles[cenario], fontsize=11)
        ax.set_xlabel("Número de caixas (N)")
        ax.set_xticks([10, 15, 20, 25, 30])
        ax.set_yscale("log")
        ax.grid(True, which="both", linestyle="--", alpha=0.5)
        ax.legend()

    axes[0].set_ylabel(ylabel)
    plt.tight_layout()
    plt.savefig(f"report/figures/{filename}", bbox_inches="tight")
    plt.close()

plot_bt_vs_bb("bt_time_mean", "bb_time_mean", "Tempo médio (ms) [escala log]", "tempo_execucao.pdf")
plot_bt_vs_bb("bt_vis_mean", "bb_vis_mean", "Nós visitados (média) [escala log]", "nos_visitados.pdf")

# ---------------------------------------------------------
# 2. Variação de capacidade W (10%, 30%, 50%, 70%) -> capacidade_w.pdf
# ---------------------------------------------------------
if os.path.exists("data/capacity_results.csv"):
    df_cap = pd.read_csv("data/capacity_results.csv")
    df_cap["cap_pct"] = (df_cap["cap_ratio"] * 100).astype(int)
    agg_cap = df_cap.groupby(["type", "cap_pct"], as_index=False).mean(numeric_only=True)

    fig, axes = plt.subplots(1, 2, figsize=(10, 4), sharey=True)
    titles = {
        "aleatoria": "Aleatórias (N = 24)",
        "correlacionada": "Correlacionadas (N = 24)",
    }

    for ax, cenario in zip(axes, ["aleatoria", "correlacionada"]):
        sub = agg_cap[agg_cap["type"] == cenario]
        ax.plot(sub["cap_pct"], sub["bt_time_ms"], marker="o", linewidth=2, label="Backtracking")
        ax.plot(sub["cap_pct"], sub["bb_time_ms"], marker="s", linewidth=2, label="Branch-and-Bound")
        ax.set_title(titles[cenario], fontsize=11)
        ax.set_xlabel("Capacidade W (% do peso total)")
        ax.set_xticks([10, 30, 50, 70])
        ax.set_yscale("log")
        ax.grid(True, which="both", linestyle="--", alpha=0.5)
        ax.legend()

    axes[0].set_ylabel("Tempo médio (ms) [escala log]")
    plt.tight_layout()
    plt.savefig("report/figures/capacidade_w.pdf", bbox_inches="tight")
    plt.close()

# ---------------------------------------------------------
# 3. Escala Branch-and-Bound (N = 40..100) -> escala_bb.pdf
# ---------------------------------------------------------
if os.path.exists("data/bb_scale.csv"):
    df_scale = pd.read_csv("data/bb_scale.csv")
    agg_scale = df_scale.groupby("N", as_index=False).agg(
        time_mean=("bb_time_ms", "mean"),
        time_std=("bb_time_ms", "std"),
        vis_mean=("bb_visited", "mean"),
    )

    fig, ax1 = plt.subplots(figsize=(6, 4))
    ax1.errorbar(
        agg_scale["N"], agg_scale["time_mean"], yerr=agg_scale["time_std"],
        marker="s", linewidth=2, capsize=4, color="tab:orange", label="Tempo (ms)"
    )
    ax1.set_title("Escala do Branch-and-Bound (Instâncias Aleatórias)")
    ax1.set_xlabel("Número de caixas (N)")
    ax1.set_ylabel("Tempo médio ± desvio padrão (ms)")
    ax1.set_xticks([40, 50, 75, 100])
    ax1.grid(True, linestyle="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig("report/figures/escala_bb.pdf", bbox_inches="tight")
    plt.close()

# Print numeric summary (mean +/- standard deviation) to stdout
print("Gráficos salvos em report/figures/!")
print("\n=== Resumo BT vs BB (Média ± Desvio Padrão em ms) ===")
for cenario in ["aleatoria", "correlacionada"]:
    print(f"\n[{cenario}]")
    sub = agg[agg["type"] == cenario]
    for _, r in sub.iterrows():
        print(
            f"N={int(r['N']):2d} | "
            f"BT: {r['bt_time_mean']:8.3f} ± {r['bt_time_std']:6.3f} ms | "
            f"BB: {r['bb_time_mean']:6.3f} ± {r['bb_time_std']:5.3f} ms"
        )