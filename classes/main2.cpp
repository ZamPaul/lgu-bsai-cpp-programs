#include<iostream>
#include<string>
using namespace std;

class Student{
    public:
        string name;
        int marks;
        int rollNo;
        int age;

    void display(){
        cout<<"name: "<< name <<"\n";
        cout<<"marks: "<< marks <<"\n";
        cout<<"age: "<< age <<"\n";
        cout<<"roll number: "<< rollNo <<"\n";
    }
};


int main(){
    Student s1;
    Student s2;
    Student s3;
    Student s4;
    Student s5;

    s1.name = "Rabia Nazir";
    s1.marks = 100;
    s1.rollNo = 29;
    s1.age = 19;

    s2.name = "Sara Waqas";
    s2.marks = 56;
    s2.rollNo = 43;
    s2.age = 30;

    s3.name = "Karan Aujla";
    s3.marks = 88;
    s3.rollNo = 37;
    s3.age = 10;

    s4.name = "Hamza Sadiq";
    s4.marks = 51;
    s4.rollNo = 61;
    s4.age = 11;

    s5.name = "Saad Rehman";
    s5.marks = 0;
    s5.rollNo = 26;
    s5.age = 88;

    cout << "Student 1: \n";
    s1.display();

    cout << "\n";

    cout << "Student 2: \n";
    s2.display();

    cout << "\n";

    cout << "Student 3: \n";
    s3.display();

    cout << "\n";

    cout << "Student 4: \n";
    s4.display();

    cout << "\n";

    cout << "Student 5: \n";
    s5.display();

    return 0;
}
