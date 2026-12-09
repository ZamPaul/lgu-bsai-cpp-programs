#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include "Board.h"
#include "UndoRedo.h"
#include "MatchHistory.h"
#include "Input.h"
using namespace std;

enum Result { ONGOING, X_WINS, O_WINS, DRAW };

class Game {
    Board board;
    UndoRedo history;
    MatchHistory& matches;
    string nameX, nameO;
    char current;

    char other(char s) const { return s == 'X' ? 'O' : 'X'; }

    string readInput(const string& name) {
        string in;
        while (true) {
            cout << name << " (" << current << ") - cell 1-" << N * N << ", u = undo, r = redo: ";
            in = readLine();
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

public:
    Game(MatchHistory& m) : matches(m), current('X') {}

    Result play() {
        nameX = readName("Player X name: ");
        while (true) {
            nameO = readName("Player O name: ");
            if (toLower(nameO) != toLower(nameX)) break;
            cout << "Names must be different.\n";
        }

        board.reset();
        history.reset();
        current = 'X';
        Result res = ONGOING;

        while (res == ONGOING) {
            board.display();
            string in = readInput(current == 'X' ? nameX : nameO);
            Move m;

            if (in == "u" || in == "U") {
                if (history.undo(m)) {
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

        char outcome = res == DRAW ? 'D' : (res == X_WINS ? 'X' : 'O');
        matches.add(nameX, nameO, outcome, board.getMoveCount());
        return res;
    }
};