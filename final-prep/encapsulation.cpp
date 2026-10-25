// Q9: Design an Employee class that encapsulates name (string) and salary (double). Salary must never be set below 0. If a negative salary is passed, set it to 0 instead. Provide getters, setters, and a display method.

#include <iostream>
#include <string>

using namespace std;

class Employee{
    private: 
        string name;
        double salary;

    public:
        void setName(string n){
            name = n;
        }

        string getName(){
            return name;
        }
        
        void setSalary(double s){
            if(s<0){
                salary=0;
                return;
            }
            salary = s;
        }

        double getSalary(){
            return salary;
        }

        void display(){
            cout << "---------------" << endl;
            cout << "Name: " << name << endl;
            cout << "Salary: " << salary << endl;
        }
};

int main(){
    Employee e1;
    Employee e2;

    e1.setName("Zamiel Paul");
    e1.setSalary(40440);

    e2.setName("Nightfall");
    e2.setSalary(-19919);

    e1.display();
    e2.display();
    
    return 0;    
}