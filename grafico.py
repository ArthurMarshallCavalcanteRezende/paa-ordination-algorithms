import pandas as pd
import matplotlib.pyplot as plt

# Lendo os CSVs gerados pelos programas C++
merge = pd.read_csv("merge_sort_resultados.csv")
heap  = pd.read_csv("heap_sort_resultados.csv")
quick = pd.read_csv("quick_sort_resultados.csv")

tamanhos = ["10k", "100k", "1M", "10M", "100M"]

plt.figure(figsize=(10, 6))

# Plotando cada algoritmo com barra de erro (desvio padrão)
plt.errorbar(tamanhos, merge["media_ms"], yerr=merge["desvio_padrao_ms"],
             marker='o', label="Merge Sort", capsize=5)
plt.errorbar(tamanhos, heap["media_ms"],  yerr=heap["desvio_padrao_ms"],
             marker='s', label="Heap Sort",  capsize=5)
plt.errorbar(tamanhos, quick["media_ms"], yerr=quick["desvio_padrao_ms"],
             marker='^', label="Quick Sort", capsize=5)

plt.title("Comparativo de desempenho — Merge Sort vs Heap Sort vs Quick Sort")
plt.xlabel("Tamanho da entrada")
plt.ylabel("Tempo médio de execução (ms)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("grafico_comparativo.png", dpi=150)
plt.show()