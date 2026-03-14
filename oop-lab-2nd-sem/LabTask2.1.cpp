#include <iostream>
using namespace std;

class Student{
    private: 
        int rollNo;
        string name;
        float gpa;

    public:
        Student(){
            gpa = 0.0;
            rollNo = 0;
            name = "";
        }

        void setName(string n){
            name = n;
        }

        string getName(){
            return name;
        }

        void setGPA(float g){
            if(g < 0.0 || g > 4.0){   
                cout << "Invalid Gpa! Must be between 0 and 4\n";
                return;
            }

            gpa = g;
        }

        float getGPA(){
            return gpa;
        }
        
        void displayInfo(){
            cout << "-----------------------\n";
            cout << "Student Details: \n";
            cout << "Roll No: " << rollNo << endl;
            cout << "Name: " << name << endl;
            cout << "GPA: " << gpa << endl;
            cout << "-----------------------\n";
        }

};

int main(){
    Student s1, s2;
    string s1Name, s2Name;
    float s1Gpa, s2Gpa;

    s1.setName("Impala");
    s1Name = s1.getName();

    s1.setGPA(3.5);
    s1Gpa = s1.getGPA();

    cout << "Name: " << s1Name << endl;
    cout << "GPA: " << s1Gpa << endl;

    cout << "-----------------------\n";

    s2.setName("Zami");
    // THIS WILL TRIGGER AN ERROR
    s2.setGPA(4.5);
    // THIS WILL WORK
    s2.setGPA(1.8);

    s2.displayInfo();

    return 0;
}