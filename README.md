# GameTree Visualizer (Othello AI)

An interactive visualizer for adversarial game-tree search algorithms (**Minimax**, **Alpha-Beta Pruning**, and **Monte Carlo Tree Search**) built with **C++23**, **Qt 6 / QML**, and **WebAssembly**.

## Features
* **Split-Screen Visualization:** Watch the search tree grow in real time on the left while playing on an $8 \times 8$ Othello board on the right.
* **Algorithms:** Step-by-step visualization of Minimax, Alpha-Beta Pruning (with cutoffs), and MCTS (UCB1).
* **Game Modes:** Play **Human vs. Bot** or watch **Bot vs. Bot** matches.
* **Bitboard Engine:** Fast 64-bit board representation (`uint64_t`) optimized for smooth browser execution via WebAssembly.

## Build & Run
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel
./gametree-visualizer
```

## Web Version
- https://detluck.github.io/gametree-visualizer/

## Related Projects
- [Pathfinding and TSP Visualizer](https://github.com/detluck/pathfinding-visualizer)
