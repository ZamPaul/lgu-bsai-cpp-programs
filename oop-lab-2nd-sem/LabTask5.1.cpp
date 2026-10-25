#include <iostream>
using namespace std;

class Student{
    private: 
        string name;
        int age;
        float marks;

    public:
        void setName(string n){
            name = n;
        }

        string getName(){
            return name;
        }

        void setAge(int a){
            if(a < 0){   
                cout << "Invalid age! Must be greater than 0\n";
                return;
            }

            age = a;
        }

        int getAge(){
            return age;
        }

        void setMarks(float m){
            if(m < 0.0 || m > 100.0){   
                cout << "Invalid age! Must be greater than 0\n";
                return;
            }

            marks = m;
        }

        float getMarks(){
            return marks;
        }

};

int main(){
    Student s1;

    s1.setName("Zamiel");
    s1.setAge(57);
    s1.setMarks(33.5);

    cout << "-----------------------\n";
    cout << "Student Details: \n";
    cout << "Name: " << s1.getName() << endl;
    cout << "Age: " << s1.getAge() << endl;
    cout << "Marks: " << s1.getMarks() << endl;
    cout << "-----------------------\n";

    return 0;
}