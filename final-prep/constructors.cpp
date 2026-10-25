// Q6: Create a BankAccount class with accountNo (int) and balance (double). Provide a default constructor (sets balance to 0), a parameterized constructor, a copy constructor, and a destructor that prints "Account closed". Write main to demonstrate all three constructors.

#include <iostream>
#include <string>

using namespace std;


class BankAccount{
    private:
        int accountNo;
        double balance;

    public: 
        BankAccount(){
            accountNo = 0;
            balance = 0.0;
        }

        BankAccount(int a, double b){
            accountNo = a;
            balance = b;
        }

        BankAccount(const BankAccount &obj){
            accountNo = obj.accountNo;
            balance = obj.balance;
        }

        ~BankAccount(){
            cout << "Account Closed" << endl;
        }

        void display(){
            cout << "Acc No: " << accountNo << endl;
            cout << "Balance: " << balance << endl;
        }
};

int main(){
    BankAccount acc1;
    BankAccount acc2(12246, 5777.9);
    BankAccount acc3(acc2);

    acc1.display();
    acc2.display();
    acc3.display();


    return 0;
}