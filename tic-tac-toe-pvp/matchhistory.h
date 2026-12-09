#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <ctime>
#include <cctype>
#include <utility>
using namespace std;

struct MatchRecord {
    string playerX, playerO;
    char outcome;
    int moves;
    long long timestamp;
    MatchRecord* next;
};

class MatchHistory {
    MatchRecord* head;
    MatchRecord* tail;
    int count;

    string lower(string s) const {
        for (size_t i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
        return s;
    }

    string dateText(long long t) const {
        time_t tt = (time_t)t;
        char buf[32];
        strftime(buf, sizeof(buf), "%d-%b %H:%M", localtime(&tt));
        return buf;
    }

    string resultText(const MatchRecord* r) const {
        if (r->outcome == 'D') return "Draw";
        return (r->outcome == 'X' ? r->playerX : r->playerO) + " won";
    }

    void printHeader() const {
        cout << left << setw(4) << "#" << setw(14) << "Date" << setw(30) << "Players"
             << setw(18) << "Result" << "Moves\n";
        cout << string(70, '-') << "\n";
    }

    void printRow(int idx, const MatchRecord* r) const {
        cout << left << setw(4) << idx << setw(14) << dateText(r->timestamp)
             << setw(30) << (r->playerX + " vs " + r->playerO)
             << setw(18) << resultText(r) << r->moves << "\n";
    }

    void swapData(MatchRecord* a, MatchRecord* b) {
        swap(a->playerX, b->playerX);
        swap(a->playerO, b->playerO);
        swap(a->outcome, b->outcome);
        swap(a->moves, b->moves);
        swap(a->timestamp, b->timestamp);
    }

    bool outOfOrder(const MatchRecord* a, const MatchRecord* b, int field, bool asc) const {
        bool greater;
        if (field == 1) greater = a->timestamp > b->timestamp;
        else if (field == 2) greater = a->moves > b->moves;
        else if (field == 3) greater = (a->outcome != 'D') > (b->outcome != 'D');
        else greater = lower(a->playerX) > lower(b->playerX);

        bool equal;
        if (field == 1) equal = a->timestamp == b->timestamp;
        else if (field == 2) equal = a->moves == b->moves;
        else if (field == 3) equal = (a->outcome != 'D') == (b->outcome != 'D');
        else equal = lower(a->playerX) == lower(b->playerX);

        if (equal) return false;
        return asc ? greater : !greater;
    }

public:
    MatchHistory() : head(NULL), tail(NULL), count(0) {}

    ~MatchHistory() {
        while (head != NULL) {
            MatchRecord* temp = head;
            head = head->next;
            delete temp;
        }
    }

    int size() const { return count; }

    void add(string px, string po, char outcome, int moves, long long ts = 0) {
        MatchRecord* node = new MatchRecord;
        node->playerX = px;
        node->playerO = po;
        node->outcome = outcome;
        node->moves = moves;
        node->timestamp = ts == 0 ? (long long)time(0) : ts;
        node->next = NULL;
        if (head == NULL) head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    void displayAll() const {
        if (head == NULL) {
            cout << "\nNo matches recorded yet.\n";
            return;
        }
        cout << "\n";
        printHeader();
        int i = 1;
        for (MatchRecord* cur = head; cur != NULL; cur = cur->next) printRow(i++, cur);
    }

    void searchByPlayer(const string& name) const {
        string key = lower(name);
        int found = 0, wins = 0, losses = 0, draws = 0;
        bool exact = false;
        int i = 1;
        for (MatchRecord* cur = head; cur != NULL; cur = cur->next, i++) {
            string x = lower(cur->playerX), o = lower(cur->playerO);
            if (x.find(key) == string::npos && o.find(key) == string::npos) continue;
            if (found == 0) {
                cout << "\n";
                printHeader();
            }
            printRow(i, cur);
            found++;
            if (x == key || o == key) {
                exact = true;
                if (cur->outcome == 'D') draws++;
                else if ((cur->outcome == 'X' && x == key) || (cur->outcome == 'O' && o == key)) wins++;
                else losses++;
            }
        }
        if (found == 0) cout << "\nNo matches found for \"" << name << "\".\n";
        else if (exact) cout << "\n" << name << ": " << wins << " wins, " << losses << " losses, " << draws << " draws\n";
    }

    void searchByResult(bool draws) const {
        int found = 0, i = 1;
        for (MatchRecord* cur = head; cur != NULL; cur = cur->next, i++) {
            if ((cur->outcome == 'D') != draws) continue;
            if (found == 0) {
                cout << "\n";
                printHeader();
            }
            printRow(i, cur);
            found++;
        }
        if (found == 0) cout << "\nNo matching matches found.\n";
    }

    void sortBy(int field, bool asc) {
        if (head == NULL) return;
        bool swapped;
        do {
            swapped = false;
            for (MatchRecord* cur = head; cur->next != NULL; cur = cur->next) {
                if (outOfOrder(cur, cur->next, field, asc)) {
                    swapData(cur, cur->next);
                    swapped = true;
                }
            }
        } while (swapped);
    }

    void clear() {
        while (head != NULL) {
            MatchRecord* temp = head;
            head = head->next;
            delete temp;
        }
        tail = NULL;
        count = 0;
    }

    void save(const string& file) const {
        ofstream out(file.c_str());
        for (MatchRecord* cur = head; cur != NULL; cur = cur->next)
            out << cur->playerX << " " << cur->playerO << " "
                << cur->outcome << " " << cur->moves << " " << cur->timestamp << "\n";
    }

    void load(const string& file) {
        ifstream in(file.c_str());
        string px, po;
        char outcome;
        int moves;
        long long ts;
        while (in >> px >> po >> outcome >> moves >> ts) add(px, po, outcome, moves, ts);
    }
};