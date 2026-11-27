# Assignment 2 — Farm Profit Optimization Simulator (C++ OOP)

Object-oriented grid farming simulation (`Ferma`, `Patrat`, `Leguma`) that maximizes end-of-horizon capital under budget, crop duration, and crop-rotation constraints.

## Architecture & Strategy

- **Global Greedy with HeapSort:** At each simulation day, evaluates all empty plots (`alegeLegumaPentruPatrat`), sorts candidate planting actions descending by heuristic score with `HeapSort`, and executes within available budget.
- **Recursive Lookahead (`calculeazaScorPotential`):** Estimates multi-step rotation chains up to depth `K = 10` (`PONDERE_VIITOR = 0.75`) instead of greedy profit/day alone.
- **Tuned Heuristics:** Strategic soil-reset bonus (`N/A` crops on previously planted plots), endgame short-cycle bonus, and adaptive low-budget scale-up logic.
- **Heap Allocation:** Allocates `Ferma` on the heap in `main.cpp` to avoid stack overflow from the `100x100` plot matrix.

## Build & Run

```bash
make build
./ferma samples/sample_small.txt output.txt
```
