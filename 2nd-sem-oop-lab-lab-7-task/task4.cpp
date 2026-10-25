#include<iostream>
using namespace std;

class Printer {
public:
    void print(int x)    { cout << "Integer: " << x << endl; }
    void print(double x) { cout << "Double: "  << x << endl; }
    void print(string x) { cout << "String: "  << x << endl; }
};

class Shape {
public:
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() override { cout << "Drawing Circle" << endl; }
};

class Rectangle : public Shape {
public:
    void draw() override { cout << "Drawing Rectangle" << endl; }
};

int main() {
    Printer p;
    p.print(10);
    p.print(3.14);
    p.print(string("OOP"));

    Shape* shapes[] = { new Circle(), new Rectangle() };
    for (int i = 0; i < 2; i++) shapes[i]->draw();

    return 0;
}