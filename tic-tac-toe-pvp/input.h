#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
using namespace std;

inline string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

inline string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

inline bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

inline string readLine() {
    string s;
    if (!getline(cin, s)) exit(0);
    return trim(s);
}

inline int readChoice(int low, int high) {
    while (true) {
        string s = readLine();
        if (isNumber(s) && s.size() <= 4) {
            int v = atoi(s.c_str());
            if (v >= low && v <= high) return v;
        }
        cout << "Invalid choice, enter " << low << "-" << high << ": ";
    }
}

inline string readName(const string& prompt) {
    while (true) {
        cout << prompt;
        string s = readLine();
        if (s.empty()) {
            cout << "Name cannot be empty.\n";
            continue;
        }
        if (s.size() > 12) s = s.substr(0, 12);
        for (size_t i = 0; i < s.size(); i++)
            if (s[i] == ' ') s[i] = '_';
        return s;
    }
}