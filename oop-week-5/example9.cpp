#include <iostream>
using namespace std;

class Student {
public:
    string name;

    void show() {
        cout << "Student Name: " << name << endl;
    }
};

int main() {
    Student *s = new Student;
    s->name = "Ali";
    s->show();
    delete s;
    return 0;
}
