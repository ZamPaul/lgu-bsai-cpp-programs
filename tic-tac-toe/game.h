#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include "Board.h"
#include "UndoRedo.h"
#include "AI.h"
using namespace std;

enum Result { ONGOING, X_WINS, O_WINS, DRAW };

class Game {
    Board board;
    UndoRedo history;
    AI ai;
    string nameX, nameO;
    char current;

    char other(char s) const { return s == 'X' ? 'O' : 'X'; }

    bool isNumber(const string& s) const {
        if (s.empty()) return false;
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] < '0' || s[i] > '9') return false;
        return true;
    }

    string readInput(const string& name) {
        string in;
        while (true) {
            cout << name << " (" << current << ") - cell 1-" << N * N << ", u = undo, r = redo: ";
            if (!(cin >> in)) exit(0);
            if (in == "u" || in == "U" || in == "r" || in == "R") return in;
            if (isNumber(in) && in.size() <= 2) {
                int cell = atoi(in.c_str());
                if (cell >= 1 && cell <= N * N) {
                    if (board.isValid((cell - 1) / N, (cell - 1) % N)) return in;
                    cout << "Cell already taken.\n";
                    continue;
                }
            }
            cout << "Invalid input.\n";
        }
    }

    Result evaluate() const {
        if (board.checkWin('X')) return X_WINS;
        if (board.checkWin('O')) return O_WINS;
        if (board.isFull()) return DRAW;
        return ONGOING;
    }

    Result play(bool vsAI, int difficulty) {
        board.reset();
        history.reset();
        current = 'X';
        Result res = ONGOING;

        while (res == ONGOING) {
            board.display();
            Move m;

            if (vsAI && current == 'O') {
                m = ai.getMove(board, 'O', difficulty);
                board.placeMove(m.row, m.col, m.symbol);
                history.recordMove(m);
                cout << "Computer plays cell " << m.row * N + m.col + 1 << ".\n";
                res = evaluate();
                if (res == ONGOING) current = 'X';
                continue;
            }

            string in = readInput(current == 'X' ? nameX : nameO);

            if (in == "u" || in == "U") {
                if (history.undo(m)) {
                    board.removeMove(m.row, m.col);
                    if (vsAI && m.symbol == 'O' && history.undo(m))
                        board.removeMove(m.row, m.col);
                    current = m.symbol;
                    cout << "Move undone.\n";
                } else {
                    cout << "Nothing to undo.\n";
                }
            } else if (in == "r" || in == "R") {
                if (history.redo(m)) {
                    board.placeMove(m.row, m.col, m.symbol);
                    current = other(m.symbol);
                    res = evaluate();
                    if (vsAI && res == ONGOING && history.redo(m)) {
                        board.placeMove(m.row, m.col, m.symbol);
                        current = other(m.symbol);
                        res = evaluate();
                    }
                    cout << "Move redone.\n";
                } else {
                    cout << "Nothing to redo.\n";
                }
            } else {
                int cell = atoi(in.c_str());
                m.row = (cell - 1) / N;
                m.col = (cell - 1) % N;
                m.symbol = current;
                board.placeMove(m.row, m.col, m.symbol);
                history.recordMove(m);
                res = evaluate();
                if (res == ONGOING) current = other(current);
            }
        }

        board.display();
        if (res == DRAW) cout << "It's a draw!\n";
        else cout << (res == X_WINS ? nameX : nameO) << " wins!\n";
        return res;
    }

public:
    Game() : current('X') {}

    Result playPvP() {
        cout << "Player X name: ";
        cin >> nameX;
        cout << "Player O name: ";
        cin >> nameO;
        return play(false, EASY);
    }

    Result playVsAI(int difficulty) {
        cout << "Your name (you play X): ";
        cin >> nameX;
        nameO = "Computer";
        return play(true, difficulty);
    }
};