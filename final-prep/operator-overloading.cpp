#include <iostream>
#include <string>

using namespace std;


class Complex {
private:
    int real, imag;
public:
    Complex(int r=0, int i=0) : real(r), imag(i) {}
    Complex operator + (Complex obj) {
        return Complex(real + obj.real, imag + obj.imag);
    }
    void display() { cout << real << "+" << imag << "i"; }
};
// c1 is the calling object, c2 is the parameter
Complex c1(2,3), c2(4,5), c3;
c3 = c1 + c2;  // c3 = (6+8i)