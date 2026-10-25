#include <iostream>
#include <string>
using namespace std;

// ─────────────────────────────────────────────────
// CLASS: Account
// Demonstrates encapsulation & access control
// ─────────────────────────────────────────────────
class Account {

private:                        // PRIVATE: hidden from outside
    string accountNumber;
    double balance;
    int    pin;

public:                         // PUBLIC: accessible interface

    // Constructor — initialises all data members
    Account(string accNo, double initialBalance, int accPin) {
        accountNumber = accNo;
        pin = accPin;
        // Validate starting balance
        if (initialBalance >= 0)
            balance = initialBalance;
        else {
            balance = 0;
            cout << "Invalid balance. Set to 0.\n";
        }
    }

    // SETTER-LIKE: deposit with validation
    void deposit(double amount) {
        if (amount > 0)
            balance += amount;
        else
            cout << "Deposit amount must be positive.\n";
    }

    // Withdraw — verifies PIN before allowing access
    virtual bool withdraw(double amount, int enteredPin) {
        if (enteredPin != pin) {
            cout << "Incorrect PIN.\n";
            return false;
        }
        if (amount > balance) {
            cout << "Insufficient funds.\n";
            return false;
        }
        balance -= amount;
        return true;
    }

    // GETTER: safe read-only access to private balance
    double getBalance() const { return balance; }
    string getAccountNumber() const { return accountNumber; }

    virtual void displayInfo() const {
        cout << "Account : " << accountNumber << "\n";
        cout << "Balance : Rs. " << balance << "\n";1
    }
};

// ─────────────────────────────────────────────────
// CLASS: SavingsAccount (inherits Account)
// Adds minimum balance rule — extends access control
// ─────────────────────────────────────────────────
class SavingsAccount : public Account {

private:
    double minBalance;  // private to SavingsAccount

public:
    SavingsAccount(string accNo, double bal, int accPin, double minBal)
        : Account(accNo, bal, accPin) {
        minBalance = (minBal >= 0) ? minBal : 0;
    }

    // Override withdraw to enforce minimum balance
    bool withdraw(double amount, int enteredPin) override {
        if (getBalance() - amount < minBalance) {
            cout << "Cannot withdraw: minimum balance of Rs. "
                 << minBalance << " must be maintained.\n";
            return false;
        }
        return Account::withdraw(amount, enteredPin);
    }

    void displayInfo() const override {
        Account::displayInfo();
        cout << "Min Balance: Rs. " << minBalance << "\n";
    }
};

// ─────────────────────────────────────────────────
// MAIN — demonstration
// ─────────────────────────────────────────────────
int main() {
    Account acc("ACC-001", 5000.0, 1234);
    SavingsAccount sav("SAV-001", 10000.0, 4321, 1000.0);

    cout << "=== Account Info ===\n";
    acc.displayInfo();

    cout << "\n--- Deposit Rs. 2000 ---\n";
    acc.deposit(2000);
    acc.displayInfo();

    cout << "\n--- Withdraw Rs. 1000 (wrong PIN) ---\n";
    acc.withdraw(1000, 9999);

    cout << "\n--- Withdraw Rs. 1000 (correct PIN) ---\n";
    acc.withdraw(1000, 1234);
    acc.displayInfo();

    cout << "\n=== Savings Account Info ===\n";
    sav.displayInfo();

    cout << "\n--- Withdraw Rs. 9500 (would break min balance) ---\n";
    sav.withdraw(9500, 4321);

    cout << "\n--- Withdraw Rs. 5000 (valid) ---\n";
    sav.withdraw(5000, 4321);
    sav.displayInfo();

    return 0;
}
