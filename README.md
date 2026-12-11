# Problema da Mochila 0/1 — Backtracking vs. Branch-and-Bound

Trabalho prático da disciplina **Projeto e Análise de Algoritmos (PAA)** — Ciência da Computação (PUC Minas, 2026/2), ministrada pelo Prof. Silvio Jamil F. Guimarães.

O objetivo do projeto é resolver de forma exata o problema clássico da **Mochila 0/1** (carregamento de um caminhão baú de capacidade $W$ com $N$ caixas de peso $w_i$ e frete $v_i$) em **C++17**, sem o uso de Programação Dinâmica, comparando duas estratégias:

1. **Backtracking:** Busca em Profundidade (DFS) com poda de viabilidade (descarta ramos cujo peso excede $W$).
2. **Branch-and-Bound:** Busca *Best-First* com fila de prioridade (`std::priority_queue`), ordenação inicial por razão $v_i / w_i$ decrescente e poda por limitante superior (*upper bound*) obtido via relaxação fracionária.

---

## Estrutura do Repositório

```text
.
├── include/
│   ├── knapsack.hpp          # Estruturas Box, Instance e Result
│   ├── backtracking.hpp      # Assinatura do solver Backtracking
│   └── branch_and_bound.hpp  # Assinatura do solver Branch-and-Bound
├── src/
│   ├── backtracking.cpp      # Implementação do Backtracking
│   ├── branch_and_bound.cpp  # Implementação do Branch-and-Bound
│   ├── main.cpp              # Leitura de instância externa, execução e verificação
│   └── benchmark.cpp         # Bateria de experimentos e geração de CSVs
├── scripts/
│   └── plot_graphs.py        # Geração dos gráficos em PDF a partir dos CSVs
├── data/                     # Arquivos CSV gerados pelo benchmark
├── report/
│   └── figures/              # Gráficos vetoriais (.pdf) usados no relatório JBCS
├── Makefile
└── README.md
```

---

## Pré-requisitos

* Compilador C++ com suporte a **C++17** (ex: `g++ >= 7`) e `make`.
* **Python 3** com `pandas` e `matplotlib` (apenas para gerar os gráficos).

---

## Compilação

Na raiz do projeto, execute:

```bash
make
```

Isso gera dois executáveis:
* `./knapsack`: resolve uma instância específica (via arquivo ou entrada padrão) com ambas as abordagens, imprime o vetor solução $x \in \{0, 1\}^N$ e valida a resposta.
* `./benchmark`: executa a bateria completa de testes experimentais e salva os resultados em `data/`.

Para limpar os binários e arquivos objeto:

```bash
make clean
```

---

## Como Executar

### 1. Resolver uma instância específica (`./knapsack`)

O formato esperado da entrada é:

```text
N W
w1 v1
w2 v2
...
wN vN
```

Onde $N$ é o número de caixas, $W$ é a capacidade máxima do caminhão, e cada linha seguinte contém o peso $w_i$ e o valor $v_i$ (inteiros positivos) de uma caixa.

**Exemplo de arquivo `entrada.txt`:**
```text
4 10
4 40
5 45
3 18
2 15
```

**Execução passando arquivo como argumento:**
```bash
./knapsack entrada.txt
```

**Ou via entrada padrão (`stdin`):**
```bash
./knapsack < entrada.txt
```

O programa executa o Backtracking e o Branch-and-Bound sobre a mesma instância, exibe o valor ótimo, peso utilizado, nós visitados, nós podados, tempo de execução (ms), o vetor binário $x$ e o resultado da função `verify` (que checa viabilidade e consistência do vetor retornado).

---

### 2. Executar os Benchmarks (`./benchmark`)

```bash
./benchmark
```

O programa cria automaticamente a pasta `data/` e gera três arquivos CSV reproduzíveis (com sementes fixas):
* `data/results.csv`: comparação direta BT vs. B&B ($N = 10$ até $30$, cenários aleatório e correlacionado $v_i = w_i + 10$, $W = 50\%$, 5 repetições).
* `data/capacity_results.csv`: impacto da variação da capacidade $W$ ($10\%, 30\%, 50\%, 70\%$ do peso total) para $N = 24$.
* `data/bb_scale.csv`: teste de escala do Branch-and-Bound para $N \in \{40, 50, 75, 100\}$ em instâncias aleatórias.

---

### 3. Gerar os Gráficos

Após rodar o `./benchmark`, execute:

```bash
python3 scripts/plot_graphs.py
```

Os gráficos vetoriais serão salvos em `report/figures/`:
* `tempo_execucao.pdf`
* `nos_visitados.pdf`
* `capacidade_w.pdf`
* `escala_bb.pdf`

---

## Equipe

* Edson Pimenta de Almeida
* Eduardo Nunes Neumann
* Kaiky França da Silva
* Luís Fernando Rodrigues Braga
* Pedro Henrique Bellone Souza e Silva
* Pedro Tinoco Lanna
* Samuel Horta de Faria
* Yan Sabarense Coelho Silva
