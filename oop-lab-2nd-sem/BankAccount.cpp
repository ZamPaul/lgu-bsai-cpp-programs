#include <iostream>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    double balance;

public:
    BankAccount() {
        accountNumber = 0;
        balance = 0.0;
    }

    void setAccount(int accNo) {
        accountNumber = accNo;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount > balance) {
            cout << "Insufficient funds." << endl;
            return;
        }
        balance -= amount;
    }

    void display() {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: PKR" << balance << endl;
    }
};