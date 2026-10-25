#include <iostream>
using namespace std;

int main() {
    int *ptr = new int;  // dynamically allocate memory
    *ptr = 25;
    cout << "Value: " << *ptr << endl;
    delete ptr;          // free memory
    return 0;
}
