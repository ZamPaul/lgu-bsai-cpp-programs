#pragma once
#include <cstdlib>
#include "Board.h"
#include "UndoRedo.h"
using namespace std;

enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 };

class AI {
    char aiSymbol, humanSymbol;

    int maxDepth() const { return N == 3 ? N * N : 5; }

    int minimax(Board& b, bool isMax, int depth, int alpha, int beta) {
        if (b.checkWin(aiSymbol)) return 100 - depth;
        if (b.checkWin(humanSymbol)) return depth - 100;
        if (b.isFull() || depth >= maxDepth()) return 0;

        int best = isMax ? -1000 : 1000;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (!b.isValid(r, c)) continue;
                b.placeMove(r, c, isMax ? aiSymbol : humanSymbol);
                int score = minimax(b, !isMax, depth + 1, alpha, beta);
                b.removeMove(r, c);
                if (isMax) {
                    if (score > best) best = score;
                    if (best > alpha) alpha = best;
                } else {
                    if (score < best) best = score;
                    if (best < beta) beta = best;
                }
                if (alpha >= beta) return best;
            }
        }
        return best;
    }

    Move randomMove(Board& b) {
        Move options[N * N];
        int count = 0;
        for (int r = 0; r < N; r++)
            for (int c = 0; c < N; c++)
                if (b.isValid(r, c)) {
                    options[count].row = r;
                    options[count].col = c;
                    options[count].symbol = aiSymbol;
                    count++;
                }
        return options[rand() % count];
    }

    bool findWinningMove(Board& b, char s, Move& m) {
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (!b.isValid(r, c)) continue;
                b.placeMove(r, c, s);
                bool wins = b.checkWin(s);
                b.removeMove(r, c);
                if (wins) {
                    m.row = r;
                    m.col = c;
                    m.symbol = aiSymbol;
                    return true;
                }
            }
        }
        return false;
    }

    Move bestMove(Board& b) {
        Move best = {-1, -1, aiSymbol};
        int bestScore = -1000;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (!b.isValid(r, c)) continue;
                b.placeMove(r, c, aiSymbol);
                int score = minimax(b, false, 1, bestScore, 1000);
                b.removeMove(r, c);
                if (score > bestScore) {
                    bestScore = score;
                    best.row = r;
                    best.col = c;
                }
            }
        }
        return best;
    }

public:
    Move getMove(Board& b, char symbol, int difficulty) {
        aiSymbol = symbol;
        humanSymbol = (symbol == 'X') ? 'O' : 'X';
        Move m;

        if (difficulty == EASY) return randomMove(b);

        if (difficulty == MEDIUM) {
            if (findWinningMove(b, aiSymbol, m)) return m;
            if (findWinningMove(b, humanSymbol, m)) return m;
            return randomMove(b);
        }

        return bestMove(b);
    }
};