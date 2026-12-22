# Classical AI Algorithms (CSE 318)

C++ implementations, benchmark datasets, experimental results, and performance reports for four classical artificial intelligence assignments from **CSE 318 (Artificial Intelligence)** at BUET. All programs use only the C++ standard library with no external dependencies.

## Repository Structure

```text
classical-ai-algorithms/
├── 1-n-puzzle-astar/
│   ├── n_puzzle.cpp
│   ├── input.txt
│   ├── output.txt
│   └── CSE318_Offline01.pdf
├── 2-max-cut-grasp/
│   ├── max_cut.cpp
│   ├── g1.rud
│   ├── benchmark_results.csv
│   ├── performance_report.pdf
│   └── assignment_spec.pdf
├── 3-mancala-minimax/
│   ├── mancala.cpp
│   └── assignment_spec.pdf
├── 4-tsp-simulated-annealing/
│   ├── tsp_sa.cpp
│   ├── performance_report.pdf
│   └── assignment_spec.pdf
├── .gitignore
└── README.md
```

## Overview

| Folder | Problem | Algorithms & Techniques | Output / Artifacts |
| :--- | :--- | :--- | :--- |
| `1-n-puzzle-astar/` | N-Puzzle Solver | A* Search, inversion parity solvability check, Hamming / Manhattan / Euclidean / Linear Conflict heuristics | Sample 3×3 `input.txt` and 3-move `output.txt` |
| `2-max-cut-grasp/` | MAX-CUT Optimization | Randomized, Greedy, Semi-Greedy (RCL), Local Search, GRASP | `benchmark_results.csv` (`G1`–`G54`), `performance_report.pdf` |
| `3-mancala-minimax/` | Mancala Game Agent | Minimax with Alpha-Beta Pruning, move ordering, 4 heuristic functions | Interactive CLI tournaments & single-game mode |
| `4-tsp-simulated-annealing/` | Travelling Salesman Problem | Nearest Neighbor Greedy, Simulated Annealing (2-Opt reversal, geometric cooling) | `output.txt` report generator, `performance_report.pdf` |

---

## Projects

### 1. N-Puzzle Solver (`1-n-puzzle-astar/`)
Solves the generalized $n$-puzzle ($n = k^2 - 1$, $k \ge 3$) using **A\* Search**, with `0` representing the blank tile.
- **Solvability check:** Uses inversion count parity (for odd $k$, inversions must be even; for even $k$, inversion parity depends on the blank tile's row index counted from the bottom).
- **Heuristics covered:** Hamming Distance, Manhattan Distance, Euclidean Distance, and Linear Conflict ($\text{Manhattan} + 2 \times \text{Linear Conflicts}$).
- **Included sample:** `input.txt` (3×3 board) and `output.txt` (optimal 3-move solution sequence).

### 2. MAX-CUT Optimization (`2-max-cut-grasp/`)
Maximizes the cut weight $w(S, \bar{S}) = \sum_{u \in S,\, v \in \bar{S}} w_{uv}$ on undirected weighted graphs across five approaches: **Simple Randomized**, **Simple Greedy**, **Semi-Greedy** (value-based and cardinality-based RCL helpers, using value-based RCL with $\alpha = 0.5$ in `main`), **Local Search** (from a random initial partition), and **GRASP** (50 iterations, $\alpha = 0.5$).

**Benchmark Summary (`benchmark_results.csv` — 54 graphs `G1`–`G54`, $\vert{}V\vert{} \in [800, 3000]$, $\vert{}E\vert{} \in [1600, 19990]$):**

| Algorithm | Mean Cut (All 54 Graphs) | Notes |
| :--- | ---: | :--- |
| Simple Randomized | 3,265.31 | Produces negative/zero cuts on 14 graphs containing negative edge weights |
| Simple Greedy | 4,706.91 | Fast deterministic baseline |
| Semi-Greedy ($\alpha = 0.5$) | 4,772.35 | Outperformed by Local Search (avg) on 39/54 graphs |
| Local Search (avg) | 4,842.73 | Starts from random partitions |
| **GRASP (best of 50)** | **5,001.35** | Beats Local Search (avg) on **54/54** graphs; beats Greedy on **51/54** (ties on `G48`, `G49`) |

- **Known bounds (24 instances):** Matches the known best cut of `6000` on both `G48` and `G49`; average gap across the 24 bounded graphs is **10.62%**.
- **Edge case:** On `G50` ($\vert{}V\vert{} = 3000, \vert{}E\vert{} = 6000$), Simple Greedy reached `5880` versus GRASP's `5872` and Local Search's average of `4951.9`.
- **Input note:** `max_cut.cpp` loads `g1.rud` directly from the current working directory.

### 3. Mancala Game Agent (`3-mancala-minimax/`)
Two-player Mancala engine (6 bins per side, 4 initial stones per bin, capture rule, extra-turn rule, and end-game sweep) powered by **Minimax with Alpha-Beta Pruning** and **move ordering** (prioritizes moves granting an extra turn, then bins with higher stone counts).

- **Heuristics** (weights `W1 = 2`, `W2 = 1`, `W3 = 3`, `W4 = 2`):
  - `H1`: `myStore - oppStore`
  - `H2`: `W1 * H1 + W2 * (mySideStones - oppSideStones)`
  - `H3`: `H2 + W3 * myExtraMoves`
  - `H4`: `H3 + W4 * myCaptures`
- **CLI Modes:**
  1. **Run Experiments:** Round-robin heuristic tournament (`20` games/pair at depth `5`) + search depth tournament using `H4` across depths `{2, 4, 6}` (`20` games/pair).
  2. **Run Single Game:** Interactive matchup with custom heuristic (`1`–`4`) and search depth for each player.

### 4. Travelling Salesman Problem (`4-tsp-simulated-annealing/`)
Compares a deterministic **Nearest Neighbor Greedy** construction heuristic ($O(N^2)$) against **Simulated Annealing (SA)** using **2-Opt segment reversal**, geometric cooling ($T_{\text{new}} = \alpha T_{\text{current}}$), and Metropolis acceptance ($P = e^{-\Delta / T}$).

- **Default SA parameters:** $T_0 = 1000.0$, cooling rate $\alpha = 0.995$, $T_{\min} = 0.001$, `100` iterations per temperature level, `100000` maximum iterations, starting from a random tour anchored at City `0`.
- **Complexity note:** Naive full-tour cost recomputation runs in $O(I \times N)$; incremental 2-Opt delta evaluation reduces cost updates to $O(1)$ per iteration ($O(I)$ total).

**Baseline Results (`performance_report.pdf` — random symmetric matrices, distances in `[10.0, 150.0]`):**

| Cities ($N$) | Greedy Cost | SA Best Cost | Improvement | Greedy Time (s) | SA Time (s) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 10 | 468.26 | 468.26 | 0.00% | 0.000004 | 0.039009 |
| 20 | 631.88 | 587.87 | +6.96% | 0.000011 | 0.047034 |
| 50 | 1082.88 | 1034.04 | +4.51% | 0.000047 | 0.071543 |
| 100 | 1822.58 | 1836.35 | -0.76% | 0.000170 | 0.115236 |
| 200 | 2800.27 | 3899.98 | -39.27% | 0.000679 | 0.187896 |

- **50-city tuning takeaways:**
  - *Initial temperature ($T_0$):* `100.0` yielded the best cost (`889.80`) vs. `1000.0` (`919.83`) and `5000.0` (`1784.54`), where high acceptance caused near-random wandering before hitting the iteration cap.
  - *Cooling rate ($\alpha$):* Slower cooling improved quality at higher runtime — `0.90` (`931.56`, `0.010527s`), `0.95` (`925.65`, `0.021050s`), `0.995` (`919.83`, `0.072096s`).
  - *Initialization (5 runs):* Random start averaged `935.12` (best `912.45`) vs. Greedy start averaging `945.88` (best `930.22`).
- **Input note:** `tsp_sa.cpp` reads an $N \times N$ cost matrix from `input.txt` in the current working directory and writes the comparison summary to `output.txt`.

---

## Requirements

- `g++` supporting **C++17** (MinGW-w64 on Windows, GCC on Linux, or Clang/GCC on macOS).

## Build & Run

Run each program from **inside its own folder** so relative file lookups (`g1.rud`, `input.txt`, `output.txt`) work out of the box.

### Windows (PowerShell)
```powershell
# MAX-CUT
cd 2-max-cut-grasp
g++ -O2 -std=c++17 max_cut.cpp -o max_cut.exe
.\max_cut.exe

# Mancala
cd ..\3-mancala-minimax
g++ -O2 -std=c++17 mancala.cpp -o mancala.exe
.\mancala.exe

# TSP (requires input.txt in this folder; writes output.txt)
cd ..\4-tsp-simulated-annealing
g++ -O2 -std=c++17 tsp_sa.cpp -o tsp_sa.exe
.\tsp_sa.exe
```

### Linux / macOS
```bash
# MAX-CUT
cd 2-max-cut-grasp
g++ -O2 -std=c++17 max_cut.cpp -o max_cut && ./max_cut

# Mancala
cd ../3-mancala-minimax
g++ -O2 -std=c++17 mancala.cpp -o mancala && ./mancala

# TSP (requires input.txt in this folder; writes output.txt)
cd ../4-tsp-simulated-annealing
g++ -O2 -std=c++17 tsp_sa.cpp -o tsp_sa && ./tsp_sa
```

## Notes
- Detailed charts and experimental discussions are included in `performance_report.pdf` inside the MAX-CUT and TSP folders.
- All algorithms were implemented and benchmarked for **CSE 318** coursework at **Bangladesh University of Engineering and Technology (BUET)**.
