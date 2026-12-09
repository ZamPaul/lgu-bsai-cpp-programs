#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
#include "Game.h"

int readChoice(int low, int high) {
    int choice;
    while (true) {
        if (cin >> choice && choice >= low && choice <= high) return choice;
        if (cin.eof()) exit(0);
        cout << "Invalid choice, try again: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int main() {
    srand((unsigned)time(0));
    int choice;
    do {
        cout << "\n=== TIC-TAC-TOE ===\n1. Player vs Player\n2. Player vs Computer\n3. Exit\nChoice: ";
        choice = readChoice(1, 3);
        if (choice == 1) {
            Game g;
            g.playPvP();
        } else if (choice == 2) {
            cout << "Difficulty:\n1. Easy\n2. Medium\n3. Hard\nChoice: ";
            int d = readChoice(1, 3);
            Game g;
            g.playVsAI(d);
        }
    } while (choice != 3);
    return 0;
}