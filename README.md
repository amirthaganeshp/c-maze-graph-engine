# C Maze & Graph Engine

Refactored from Georgia Tech **CSE 6010 (Computational Problem Solving)** into a clean, zero-global, strict-C11 (`-Wall -Wextra -Werror`) adjacency-list graph & maze solver with AddressSanitizer/UBSan CI and an interactive HTML5 Canvas visualizer.

**Live Interactive Visualizer:** https://amirthaganeshp.github.io/c-maze-graph-engine/

## Architecture
- **`include/maze_graph.h` & `src/graph.c`:** Heap-allocated `MazeGraph` adjacency lists (`maze_graph_create` / `maze_graph_free`) and seeded iterative randomized DFS maze generator (`maze_generate_dfs`).
- **`src/maze_solver.c`:** Unweighted shortest-path **BFS** (`maze_solve_bfs`), **DFS** (`maze_solve_dfs`), **A\*** with Manhattan heuristic (`maze_solve_astar`), and ASCII maze printer.
- **`tests/test_maze.c`:** C unit test suite verified under GCC `-fsanitize=address,undefined` in CI.
- **`docs/`:** Interactive browser pathfinding studio (BFS, DFS, A*, randomized maze generator, custom wall painting, and side-by-side benchmark table).

## Build & Test (Linux / macOS / WSL)

```bash
make all
./maze_cli 8 12 42
make test-asan
```
