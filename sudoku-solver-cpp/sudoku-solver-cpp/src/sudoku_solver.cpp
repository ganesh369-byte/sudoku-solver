/*
 * Sudoku Solver using Backtracking + Recursion
 * -----------------------------------------------
 * Approach:
 *  1. Find the next empty cell (value 0).
 *  2. Try placing digits 1-9 in that cell.
 *  3. For each digit, check row/column/3x3-box validity.
 *  4. If valid, place it and recurse to the next empty cell.
 *  5. If the recursive call fails, undo (backtrack) and try the next digit.
 *  6. If no digit works, return false so the caller backtracks further.
 */

#include <iostream>
#include <chrono>

const int N = 9;

// Checks whether placing `num` at grid[row][col] is valid
bool isValid(int grid[N][N], int row, int col, int num) {
    // Row and column check
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    // 3x3 sub-box check
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[startRow + i][startCol + j] == num)
                return false;

    return true;
}

// Finds the next empty cell. Returns false if the board is full.
bool findEmptyCell(int grid[N][N], int &row, int &col) {
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0)
                return true;
        }
    }
    return false;
}

// Core recursive backtracking solver
bool solve(int grid[N][N]) {
    int row, col;

    // Base case: no empty cells left means the puzzle is solved
    if (!findEmptyCell(grid, row, col))
        return true;

    for (int num = 1; num <= 9; num++) {
        if (isValid(grid, row, col, num)) {
            grid[row][col] = num;

            if (solve(grid))
                return true;

            grid[row][col] = 0; // backtrack
        }
    }

    return false; // no digit worked, trigger backtracking up the call stack
}

void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            std::cout << grid[i][j];
            if (j != N - 1) std::cout << " ";
            if ((j + 1) % 3 == 0 && j != N - 1) std::cout << "| ";
        }
        std::cout << "\n";
        if ((i + 1) % 3 == 0 && i != N - 1) {
            std::cout << "------+-------+------\n";
        }
    }
}

bool isInitialBoardValid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            int num = grid[row][col];
            if (num == 0) continue;

            grid[row][col] = 0; // temporarily clear to check against itself
            bool valid = isValid(grid, row, col, num);
            grid[row][col] = num;

            if (!valid) return false;
        }
    }
    return true;
}

int main() {
    int grid[N][N] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    std::cout << "Input Puzzle:\n";
    printGrid(grid);
    std::cout << "\n";

    if (!isInitialBoardValid(grid)) {
        std::cout << "Invalid puzzle: conflicting initial values.\n";
        return 1;
    }

    auto start = std::chrono::high_resolution_clock::now();
    bool solved = solve(grid);
    auto end = std::chrono::high_resolution_clock::now();

    if (solved) {
        std::cout << "Solved Puzzle:\n";
        printGrid(grid);

        std::chrono::duration<double, std::milli> elapsed = end - start;
        std::cout << "\nSolved in " << elapsed.count() << " ms\n";
    } else {
        std::cout << "No solution exists for the given puzzle.\n";
    }

    return 0;
}
