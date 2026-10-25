#include<iostream>
using namespace std;

class Calculator {
public:
    int    add(int a, int b)           { return a + b; }
    float  add(float a, float b)       { return a + b; }
    int    add(int a, int b, int c)    { return a + b + c; }
};

int main() {
    Calculator calc;
    cout << "Sum of two integers: "   << calc.add(10, 5)        << endl;
    cout << "Sum of two floats: "     << calc.add(4.5f, 4.2f)   << endl;
    cout << "Sum of three integers: " << calc.add(10, 10, 10)   << endl;
    return 0;
}