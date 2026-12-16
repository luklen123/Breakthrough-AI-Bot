# Breakthrough-AI-Bot

[![build](https://github.com/luklen123/Breakthrough-AI-Bot/actions/workflows/build.yml/badge.svg)](https://github.com/luklen123/Breakthrough-AI-Bot/actions/workflows/build.yml)

A C++ engine for [Breakthrough](https://en.wikipedia.org/wiki/Breakthrough_(board_game)), an 8×8 game where each side tries to get one piece to the opponent's back rank. The engine searches the game tree with alpha-beta pruning on a bitboard representation of the board. You can play against it, watch two bots play each other, or plug it into an external referee.

## How it works

**Board.** The position is two `uint64_t` bitboards, one per side; bit *i* is set when that side has a piece on square *i* (a1 = 0, h1 = 7, a8 = 56, h8 = 63). Move generation works on all pieces at once: one shift per direction (forward = 8, diagonals = 7 and 9) and a mask that stops pieces on the a- or h-file from wrapping around to the other edge. Target squares are then read off the result with `ctz`.

**Search.** Minimax with alpha-beta pruning to a fixed depth of 7 plies. Plain minimax is kept in the code as a reference implementation, so both can be compared on the same positions.

**Evaluation.** A weighted sum of three terms, computed with `popcount` on masked bitboards:

| Term | What it measures | Weight (middlegame / endgame) |
|---|---|---|
| Material | difference in number of pieces | 10 / 5 |
| Progression | how far pieces have advanced; rank weights 0, 0, 1, 2, 5, 10, 20, 10000 | 60 / 85 |
| Safety | pieces defended diagonally by another piece of the same side | 30 / 10 |

The endgame weights apply when 12 or fewer pieces are left, where pushing a piece through matters more than keeping the structure. Won and lost positions score ±10⁹.

## Build

Any C++17 compiler (GCC or Clang):

```bash
mkdir -p bin
g++ -O3 -std=c++17 main.cpp -o bin/breakthrough             # game and bot mode
g++ -O3 -std=c++17 contest_main.cpp -o bin/breakthrough_bot  # referee protocol
```

Or with Docker (builds the referee binary):

```bash
docker build -t breakthrough-bot .
```

## Usage

| Command | What it does |
|---|---|
| `./bin/breakthrough` | Interactive game: choose `W` (you play White), `B` (you play Black) or `N` (bot vs bot) |
| `./bin/breakthrough bot W` / `bot B` | Bot reads the opponent's moves from stdin and writes its own to stdout, e.g. `c2 c3` |
| `python3 judge.py [binary]` | Runs two `bot` processes against each other and prints the game and the winner (default binary: `./bin/breakthrough`) |
| `./bin/breakthrough_bot` | Same engine behind the course referee protocol (board size and player id on stdin, coordinates as `x y` pairs) |

The engine prints the number of visited nodes and the time per move to stderr.

## Benchmarks

30 positions from `positions.txt`: the start position and positions after 10, 20 and 30 plies of engine play. Apple M4, Apple clang 17, `-O3 -march=native`. Every time is the median of 5 runs. Before measuring, `bench.cpp` checks that alpha-beta and minimax return the same score on every position at depths 1–5.

**Alpha-beta vs minimax** (nodes summed over all 30 positions):

| Depth | Minimax nodes | Alpha-beta nodes | Nodes saved |
|---:|---:|---:|---:|
| 2 | 19 965 | 8 217 | 58.8% |
| 3 | 521 000 | 128 174 | 75.4% |
| 4 | 13 532 726 | 882 904 | 93.5% |
| 5 | 360 975 750 | 13 197 131 | 96.3% |

The effective branching factor of minimax is about 26, the average number of legal moves. For alpha-beta it alternates between about 7 at even depths (from depth 4 on) and 15–19 at odd ones, the usual odd/even effect of alpha-beta.

**Alpha-beta speed:**

| Depth | Nodes/s | Median time per move | Max time per move |
|---:|---:|---:|---:|
| 5 | 115 M | 3.3 ms | 8.0 ms |
| 6 | 113 M | 18.6 ms | 62.5 ms |
| 7 | 119 M | 404 ms | 1.27 s |

With perfect move ordering, alpha-beta would need roughly b⁴ + b³ ≈ 0.4 M leaf nodes per position at depth 7 (b ≈ 25 moves per position). The engine currently visits about 56 M, so it is about two orders of magnitude away from the best case.

Reproduce:

```bash
mkdir -p bin
g++ -O3 -march=native -std=c++17 bench.cpp -o bin/bench
./bin/bench > results.csv
python3 analyze_bench.py results.csv
```

## Project layout

```
structures.cpp     GameState, Move and SearchResult
functions.cpp      move generation, evaluation, minimax, alpha-beta
game.cpp           interactive, bot and referee modes
main.cpp           entry point for the game and bot mode
contest_main.cpp   entry point for the referee protocol
judge.py           bot vs bot referee
gen_positions.cpp  generates the benchmark positions in positions.txt
bench.cpp          correctness check and benchmark, writes CSV
analyze_bench.py   turns the benchmark CSV into the tables above
```

## Limitations and next steps

- The search depth is fixed, with no time limit. At depth 7 a move takes 0.4 s (median) and up to 1.3 s, and every extra ply multiplies the time by roughly 15–20.
- Moves are searched in generation order, without move ordering or a transposition table, which is why alpha-beta is far from its best case.

Next: iterative deepening with a per-move time budget, Zobrist hashing with a transposition table, and move ordering (captures and killer moves first), measured against the current version on the same positions.