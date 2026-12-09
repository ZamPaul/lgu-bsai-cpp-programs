#include <iostream>
using namespace std;
#include "Game.h"

const string HISTORY_FILE = "history.txt";

void historyMenu(MatchHistory& history) {
    int choice;
    do {
        cout << "\n=== MATCH HISTORY ===\n1. View all\n2. Search by player\n3. Search by result\n"
             << "4. Sort\n5. Clear history\n6. Back\nChoice: ";
        choice = readChoice(1, 6);
        if (choice == 1) {
            history.displayAll();
        } else if (choice == 2) {
            history.searchByPlayer(readName("Player name: "));
        } else if (choice == 3) {
            cout << "1. Draws\n2. Wins\nChoice: ";
            history.searchByResult(readChoice(1, 2) == 1);
        } else if (choice == 4) {
            cout << "Sort by:\n1. Date\n2. Number of moves\n3. Result\n4. Player X name\nChoice: ";
            int field = readChoice(1, 4);
            cout << "1. Ascending\n2. Descending\nChoice: ";
            bool asc = readChoice(1, 2) == 1;
            history.sortBy(field, asc);
            history.displayAll();
        } else if (choice == 5) {
            history.clear();
            history.save(HISTORY_FILE);
            cout << "History cleared.\n";
        }
    } while (choice != 6);
}

int main() {
    MatchHistory history;
    history.load(HISTORY_FILE);

    int choice;
    do {
        cout << "\n=== TIC-TAC-TOE ===\n1. Play (Player vs Player)\n2. Match History\n3. Exit\nChoice: ";
        choice = readChoice(1, 3);
        if (choice == 1) {
            Game g(history);
            g.play();
            history.save(HISTORY_FILE);
        } else if (choice == 2) {
            historyMenu(history);
        }
    } while (choice != 3);
    return 0;
}