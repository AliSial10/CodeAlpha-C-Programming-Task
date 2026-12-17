#include <iostream>
#include <limits>

using namespace std;

const int N = 9;

void printGrid(int grid[N][N]) {
    cout << "\n+-------+-------+-------+\n";
    for (int row = 0; row < N; ++row) {
        cout << "| ";
        for (int col = 0; col < N; ++col) {
            if (grid[row][col] == 0)
                cout << ". ";
            else
                cout << grid[row][col] << " ";

            if ((col + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";
        if ((row + 1) % 3 == 0) {
            cout << "+-------+-------+-------+\n";
        }
    }
}

bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check row and column
    for (int i = 0; i < N; ++i) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return false;
        }
    }

    // Check 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[startRow + r][startCol + c] == num) {
                return false;
            }
        }
    }
    return true;
}

bool isInitialBoardValid(int grid[N][N]) {
    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < N; ++col) {
            int val = grid[row][col];
            if (val != 0) {
                grid[row][col] = 0;
                bool ok = isSafe(grid, row, col, val);
                grid[row][col] = val;
                if (!ok) return false;
            }
        }
    }
    return true;
}

bool findEmptyCell(int grid[N][N], int& row, int& col) {
    for (row = 0; row < N; ++row) {
        for (col = 0; col < N; ++col) {
            if (grid[row][col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool solveSudoku(int grid[N][N]) {
    int row = 0, col = 0;
    if (!findEmptyCell(grid, row, col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= 9; ++num) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solveSudoku(grid)) {
                return true;
            }

            grid[row][col] = 0; // Backtrack
        }
    }
    return false;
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

    int choice;
    cout << "========================================\n";
    cout << "       Sudoku Solver (Backtracking)     \n";
    cout << "========================================\n";
    cout << "1. Solve Sample Sudoku Puzzle\n";
    cout << "2. Enter Custom 9x9 Sudoku Puzzle\n";
    cout << "Choose an option: ";

    if (!(cin >> choice)) {
        cout << "Invalid input.\n";
        return 1;
    }

    if (choice == 2) {
        cout << "Enter 9 rows of 9 numbers (0 for empty cells), separated by spaces:\n";
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) {
                while (!(cin >> grid[r][c]) || grid[r][c] < 0 || grid[r][c] > 9) {
                    cout << "Invalid value at row " << r + 1 << ", col " << c + 1
                         << ". Enter 0-9: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
        }
    }

    cout << "\nInitial Sudoku Grid:";
    printGrid(grid);

    if (!isInitialBoardValid(grid)) {
        cout << "\n[Error] The initial Sudoku board violates Sudoku rules.\n";
        return 0;
    }

    if (solveSudoku(grid)) {
        cout << "\nSolved Sudoku Grid:";
        printGrid(grid);
    } else {
        cout << "\nNo solution exists for the given Sudoku puzzle.\n";
    }

    return 0;
}