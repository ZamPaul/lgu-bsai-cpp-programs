#include <iostream>
using namespace std;

class Student {
private:
    int marks;

public:
    void setMarks(int m) {
        if (m >= 0 && m <= 100) {
            marks = m;
        } else {
            cout << "Invalid marks!" << endl;
        }
    }

    int getMarks() {
        return marks;
    }
};

int main() {
    Student s1;
    s1.setMarks(90);
    cout << "Marks: " << s1.getMarks() << endl;
    s1.setMarks(150);  // invalid
    return 0;
}
