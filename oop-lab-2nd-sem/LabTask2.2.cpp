#include <iostream>
using namespace std;

class Employee{
    private: 
        int id;
        string name;
        float salary;

    public:
        Employee(){
            salary = 0.0;
            id = 0;
            name = "";
        }

        void setEmployeeData(int i, string n, float s){
            id = i;
            name = n;
            if(s<0.0){
                cout << "Salary cannot be negative!\n";
                return;
            }
            salary = s;
        }

        void increaseSalary(float percent){
            if(percent<=0.0){
                cout << "Percentage should be greater than zero!\n";
                return;
            }
            salary += (percent/100)*salary;
        }

        float getSalary(){
            return salary;
        }
        
        void display(){
            cout << "-----------------------\n";
            cout << "Employee Details: \n";
            cout << "Id: " << id << endl;
            cout << "Name: " << name << endl;
            cout << "Salary: " << salary << endl;
            cout << "-----------------------\n";
        }

};

int main(){
    Employee e1, e2;
    float e1Salary;

    // this will give an error message
    e1.setEmployeeData(101, "Pluto", -40000);
    e1.setEmployeeData(101, "Pluto", 101000);
    e1Salary = e1.getSalary();

    e2.setEmployeeData(105, "Paglu", 50000);
    // details before salary increase
    cout << "Details before Salary Increment: \n";
    e2.display();
    // salary increased by 30 percent
    e2.increaseSalary(30);
    // details after salary increase
    cout << "Details after 30% Salary Increment: \n";
    e2.display();

    return 0;
}