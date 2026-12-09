#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int N = 4;

class Board {
    char cells[N][N];
    int moveCount;

public:
    Board() { reset(); }

    void reset() {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                cells[i][j] = ' ';
        moveCount = 0;
    }

    bool isValid(int r, int c) const {
        return r >= 0 && r < N && c >= 0 && c < N && cells[r][c] == ' ';
    }

    bool placeMove(int r, int c, char symbol) {
        if (!isValid(r, c)) return false;
        cells[r][c] = symbol;
        moveCount++;
        return true;
    }

    void removeMove(int r, int c) {
        if (r >= 0 && r < N && c >= 0 && c < N && cells[r][c] != ' ') {
            cells[r][c] = ' ';
            moveCount--;
        }
    }

    bool checkWin(char s) const {
        for (int i = 0; i < N; i++) {
            bool row = true, col = true;
            for (int j = 0; j < N; j++) {
                if (cells[i][j] != s) row = false;
                if (cells[j][i] != s) col = false;
            }
            if (row || col) return true;
        }
        bool d1 = true, d2 = true;
        for (int i = 0; i < N; i++) {
            if (cells[i][i] != s) d1 = false;
            if (cells[i][N - 1 - i] != s) d2 = false;
        }
        return d1 || d2;
    }

    bool isFull() const { return moveCount == N * N; }
    int getMoveCount() const { return moveCount; }
    char getCell(int r, int c) const { return cells[r][c]; }

    void display() const {
        int w = to_string(N * N).size();
        cout << "\n";
        for (int i = 0; i < N; i++) {
            cout << " ";
            for (int j = 0; j < N; j++) {
                if (cells[i][j] == ' ') cout << setw(w) << (i * N + j + 1);
                else cout << setw(w) << cells[i][j];
                if (j < N - 1) cout << " | ";
            }
            cout << "\n";
            if (i < N - 1) {
                for (int j = 0; j < N; j++) {
                    cout << string(w + 2, '-');
                    if (j < N - 1) cout << "+";
                }
                cout << "\n";
            }
        }
        cout << "\n";
    }
};