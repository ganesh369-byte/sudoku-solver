# Sudoku Solver (C++) — Backtracking & Recursion

A 9x9 Sudoku solver implemented in C++ using a classic **backtracking** algorithm with **recursion**.

## How it works

1. Scan the board for the next empty cell (`0`).
2. Try digits `1`–`9` in that cell.
3. For each digit, validate against:
   - the current **row**
   - the current **column**
   - the current **3x3 sub-box**
4. If valid, place the digit and **recurse** into the next empty cell.
5. If the recursive call eventually fails, **undo** the placement (backtrack) and try the next digit.
6. If no digit from `1`–`9` works for a cell, return `false` so the previous call backtracks further.
7. The puzzle is solved once no empty cells remain.

This is a depth-first search over the space of possible digit placements, pruned by the row/column/box validity check at each step.

## Build & Run

### Using g++ directly
```bash
g++ -O2 -std=c++17 src/sudoku_solver.cpp -o sudoku_solver
./sudoku_solver
```

### Using the included Makefile
```bash
make
./sudoku_solver
```

## Project structure
```
sudoku-solver-cpp/
├── src/
│   └── sudoku_solver.cpp   # core solver + main()
├── Makefile
├── .gitignore
└── README.md
```

## Sample output
```
Input Puzzle:
5 3 0 | 0 7 0 | 0 0 0
6 0 0 | 1 9 5 | 0 0 0
0 9 8 | 0 0 0 | 0 6 0
------+-------+------
8 0 0 | 0 6 0 | 0 0 3
4 0 0 | 8 0 3 | 0 0 1
7 0 0 | 0 2 0 | 0 0 6
------+-------+------
0 6 0 | 0 0 0 | 2 8 0
0 0 0 | 4 1 9 | 0 0 5
0 0 0 | 0 8 0 | 0 7 9

Solved Puzzle:
5 3 4 | 6 7 8 | 9 1 2
6 7 2 | 1 9 5 | 3 4 8
1 9 8 | 3 4 2 | 5 6 7
------+-------+------
8 5 9 | 7 6 1 | 4 2 3
4 2 6 | 8 5 3 | 7 9 1
7 1 3 | 9 2 4 | 8 5 6
------+-------+------
9 6 1 | 5 3 7 | 2 8 4
2 8 7 | 4 1 9 | 6 3 5
3 4 5 | 2 8 6 | 1 7 9

Solved in 0.56 ms
```

## Possible extensions
- Read puzzles from a `.txt` or `.csv` file
- Accept user input from the CLI
- Generate random solvable puzzles
- Step-by-step visualization of the backtracking process
- Optimize cell selection using **constraint propagation** (e.g. minimum remaining values heuristic) instead of scanning left-to-right

## License
MIT
