#include <iostream>
using namespace std;

class Student
{
private:
    int marks; // private data

public:
    void setMarks(int m)
    { // setter
        marks = m;
    }

    int getMarks()
    { // getter
        return marks;
    }
};

int main()
{
    Student s1;
    s1.setMarks(85);
    cout << "Marks: " << s1.getMarks() << endl;
    return 0;
}
