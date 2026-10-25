#include <iostream>
using namespace std;

class BankAccount {
private:
    double balance;

public:
    void setBalance(double b) {
        if (b >= 0) {
            balance = b;
        } else {
            cout << "Balance cannot be negative!" << endl;
        }
    }

    double getBalance() {
        return balance;
    }
};

int main() {
    BankAccount acc;
    acc.setBalance(5000);
    cout << "Current Balance: " << acc.getBalance() << endl;
    return 0;
}
