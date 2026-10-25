#include <iostream>
using namespace std;

int main() {
    int a = 50;
    int *p = &a;

    cout << "Original value: " << a << endl;
    *p = 100;
    cout << "Updated value: "  << a << endl;

    return 0;
}
