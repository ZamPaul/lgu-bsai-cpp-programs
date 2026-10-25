#include <string>
#include <iostream>
using namespace std;

class BankAccount {
    public:
        string accountType;
        double balance;

        BankAccount(string type, double bal) {
            accountType = type;
            balance = bal;
        }

        virtual void calculateInterest() {
            cout << "Base class interest" << endl;
        }

        void display() {
            cout << "Account Type: " << accountType << endl;
        }
};

class SavingsAccount : public BankAccount {
    public:
        SavingsAccount(double bal) : BankAccount("Savings Account", bal) {}

        void calculateInterest() {
            double interest = balance * 0.05;
            display();
            cout << "Interest Rate: 5%" << endl;
            cout << "Calculated Interest: " << interest << endl;
            cout << endl;
        }
};

class CurrentAccount : public BankAccount {
    public:
        CurrentAccount(double bal) : BankAccount("Current Account", bal) {}

        void calculateInterest() {
            double interest = balance * 0.02;
            display();
            cout << "Interest Rate: 2%" << endl;
            cout << "Calculated Interest: " << interest << endl;
            cout << endl;
        }
};

class FixedDepositAccount : public BankAccount {
    public:
        FixedDepositAccount(double bal) : BankAccount("Fixed Deposit Account", bal) {}

        void calculateInterest() {
            double interest = balance * 0.08;
            display();
            cout << "Interest Rate: 8%" << endl;
            cout << "Calculated Interest: " << interest << endl;
            cout << endl;
        }
};

int main() {
    BankAccount* ptr;

    SavingsAccount s(10000);
    CurrentAccount c(15000);
    FixedDepositAccount f(20000);

    ptr = &s;
    ptr->calculateInterest();

    ptr = &c;
    ptr->calculateInterest();

    ptr = &f;
    ptr->calculateInterest();

    return 0;
}