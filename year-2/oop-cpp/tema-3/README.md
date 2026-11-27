# Assignment 3 — Bot Arena Pathfinding Agent (C++ OOP)

Modular turn-based arena bot (`Arena`, `Bot`, `GameEngine`, `Position`) competing on a dynamic grid with walls, fire hazards, multipliers (`D`, `T`), jump unlocks (`J`), and an exit portal under a strict tick limit.

## Architecture & Pathfinding

- **`Arena`:** Dynamically allocated 2D `std::string**` grid implementing Rule-of-Three memory management (destructor `cleanup()`, deep copy constructor, self-assignment-safe copy assignment operator).
- **`Bot`:** Encapsulates position, `long` score, multiplier state, and jump ability.
- **`GameEngine`:**
  - **Double BFS (`calculateDistances`):** Computes shortest paths from both the bot's current position and the exit portal (including 2-cell jumps over safe intermediate tiles when `hasJump` is active).
  - **Reachability Safety Check:** Selects only targets satisfying `distToResource + distResourceToExit <= remainingTicks`.
  - **Real-time Opponent Sync:** Parses opponent `MOVE` events on each `TICK` stream line and immediately clears claimed cells.

## Build & Run

```bash
make build
./arena < samples/sample_input.txt
```
