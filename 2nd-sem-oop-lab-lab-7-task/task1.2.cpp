#include <iostream>
using namespace std;

class Person {
public:
    virtual void showRole() {
        cout << "I am a Person." << endl;
    }
};

class Student : public Person {
public:
    void showRole() override {
        cout << "I am a Student." << endl;
    }
};

class Teacher : public Person {
public:
    void showRole() override {
        cout << "I am a Teacher." << endl;
    }
};

int main() {
    Student s;
    Teacher t;

    s.showRole();
    t.showRole();

    return 0;
}