#pragma once
#include "Board.h"
using namespace std;

struct Move {
    int row, col;
    char symbol;
};

class Stack {
    Move data[N * N];
    int top;

public:
    Stack() : top(-1) {}

    bool isEmpty() const { return top == -1; }
    bool isFull() const { return top == N * N - 1; }
    int size() const { return top + 1; }
    void clear() { top = -1; }

    bool push(Move m) {
        if (isFull()) return false;
        data[++top] = m;
        return true;
    }

    bool pop(Move& m) {
        if (isEmpty()) return false;
        m = data[top--];
        return true;
    }

    bool peek(Move& m) const {
        if (isEmpty()) return false;
        m = data[top];
        return true;
    }
};

class UndoRedo {
    Stack undoStack, redoStack;

public:
    void recordMove(Move m) {
        undoStack.push(m);
        redoStack.clear();
    }

    bool undo(Move& m) {
        if (!undoStack.pop(m)) return false;
        redoStack.push(m);
        return true;
    }

    bool redo(Move& m) {
        if (!redoStack.pop(m)) return false;
        undoStack.push(m);
        return true;
    }

    bool canUndo() const { return !undoStack.isEmpty(); }
    bool canRedo() const { return !redoStack.isEmpty(); }

    void reset() {
        undoStack.clear();
        redoStack.clear();
    }
};