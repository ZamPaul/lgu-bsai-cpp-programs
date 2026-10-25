#include <iostream>
using namespace std;

class Animal {
public:
    virtual void makeSound() {
        cout << "Some animal sound." << endl;
    }
};

class Dog : public Animal {
public:
    void makeSound() {
        cout << "Dog barks." << endl;
    }
};

class Cat : public Animal {
public:
    void makeSound() {
        cout << "Cat meows." << endl;
    }
};

class Cow : public Animal {
public:
    void makeSound() {
        cout << "Cow moos 🐮🐮" << endl;
    }
};

int main() {
    Animal* ptr;

    Dog d;
    Cat c;
    Cow cw;

    ptr = &d;
    ptr->makeSound();

    ptr = &c;
    ptr->makeSound();

    ptr = &cw;
    ptr->makeSound();

    return 0;
}