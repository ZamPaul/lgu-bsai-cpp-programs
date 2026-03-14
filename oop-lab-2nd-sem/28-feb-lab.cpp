#include <iostream>
#include <string>
using namespace std;

class Car{
    private:
        int year;
        string model;
        string make;

    public:
        void setCarDetails(string mk, string mdl, int yr){
            year = yr;
            model = mdl;
            make = mk;
        }

        string getMake(){
            return make;
        }

        string getModel(){
            return model;
        }

        int getYear(){
            return year;
        }

        void start(){
            cout << model << " start ho gyi\n";
        }

        void stop(){
            cout << model << " band ho gyi\n";
        }

        void drive(int speed){
            cout << "Sary hatt jao meri " << model << " aa rahi\n";
            cout << "Speed check kr bhai: " << speed << " km/h\n";
        }

        void display(){
            cout << "-----------------------\n";
            cout << "Car Details: \n";
            cout << "Make: " << make << endl;
            cout << "Model: " << model << endl;
            cout << "Year: " << year << endl;
            cout << "-----------------------\n";
        }
};

int main(){
    Car M4;    
    M4.setCarDetails("BMW", "M4", 2016);
    
    M4.display();

    M4.start();
    M4.drive(300);
    M4.stop();

    return 0;
}