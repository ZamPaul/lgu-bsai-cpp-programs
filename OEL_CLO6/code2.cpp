#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
using namespace std;

// ── Base Class: Account ─────────────────────────────────
class Account
{
protected:
    string accountNumber, holderName;

public:
    Account() : accountNumber("N/A"), holderName("Unknown") {}
    Account(const string &n, const string &h) : accountNumber(n), holderName(h) {}
    virtual ~Account() {}
    string getAccountNumber() const { return accountNumber; }
    string getHolderName() const { return holderName; }
    virtual void displayInfo() const
    {
        cout << "  Account: " << accountNumber << "  Holder: " << holderName << "\n";
    }
};

// ── Level-1 Derived: BankAccount ─────────────────────────
class BankAccount : public Account
{
protected:
    double balance;
    string bankName;

public:
    BankAccount() : Account(), balance(0), bankName("Unknown") {}
    BankAccount(const string &n, const string &h, double b, const string &bk)
        : Account(n, h), balance(b), bankName(bk) {}
    virtual void deposit(double amt)
    {
        if (amt <= 0)
            throw invalid_argument("Amount must be positive.");
        balance += amt;
        cout << fixed << setprecision(2) << "  Deposited Rs." << amt << "  Bal: Rs." << balance << "\n";
    }
    virtual void withdraw(double amt)
    {
        if (amt <= 0)
            throw invalid_argument("Amount must be positive.");
        if (amt > balance)
            throw runtime_error("Insufficient funds.");
        balance -= amt;
        cout << fixed << setprecision(2) << "  Withdrawn Rs." << amt << "  Bal: Rs." << balance << "\n";
    }
    double getBalance() const { return balance; }
    virtual void displayInfo() const override
    {
        Account::displayInfo();
        cout << "  Bank: " << bankName << "  Balance: Rs." << balance << "\n";
    }
};

// ── Level-2 Derived: SavingsAccount ──────────────────────
class SavingsAccount : public BankAccount
{
    double interestRate;

public:
    SavingsAccount(const string &n, const string &h,
                   double b, const string &bk, double r)
        : BankAccount(n, h, b, bk), interestRate(r) {}
    void applyInterest()
    {
        double interest = balance * interestRate;
        balance += interest;
        cout << "  Interest @" << (interestRate * 100) << "%: Rs." << interest << "  Bal: Rs." << balance << "\n";
    }
    virtual void displayInfo() const override
    {
        cout << "\n  *** SAVINGS ACCOUNT ***\n";
        BankAccount::displayInfo();
        cout << "  Rate: " << (interestRate * 100) << "% p.a.\n";
    }
};

// ── Level-2 Derived: CurrentAccount ──────────────────────
class CurrentAccount : public BankAccount
{
    double overdraftLimit;

public:
    CurrentAccount(const string &n, const string &h,
                   double b, const string &bk, double lim)
        : BankAccount(n, h, b, bk), overdraftLimit(lim) {}
    virtual void withdraw(double amt) override
    {
        if (amt <= 0)
            throw invalid_argument("Amount must be positive.");
        if ((balance - amt) < -overdraftLimit)
            throw runtime_error("Overdraft limit exceeded.");
        balance -= amt;
        cout << "  Withdrawn Rs." << amt << "  Bal: Rs." << balance << "\n";
        if (balance < 0)
            cout << "  [!] Overdraft: Rs." << (-balance) << "\n";
    }
    virtual void displayInfo() const override
    {
        cout << "\n  *** CURRENT ACCOUNT ***\n";
        BankAccount::displayInfo();
        cout << "  Overdraft Limit: Rs." << overdraftLimit << "\n";
    }
};

// ── Main: Demonstration ───────────────────────────────────
int main()
{
    // SavingsAccount demo
    SavingsAccount savings("SA-202", "Fatima Malik", 50000.0, "MCB", 0.075);
    savings.displayInfo();
    savings.deposit(5000.0);
    savings.applyInterest();
    savings.withdraw(3000.0);

    // CurrentAccount demo (with overdraft)
    CurrentAccount current("CA-303", "Zaid Enterprises", 20000.0, "UBL", 10000.0);
    current.displayInfo();
    current.deposit(3000.0);
    try
    {
        current.withdraw(35000.0);
    } // exceeds overdraft
    catch (const exception &e)
    {
        cout << "  [ERROR] " << e.what() << "\n";
    }

    // Polymorphism demo
    Account *accounts[] = {
        new BankAccount("BA-401", "Sana Javed", 8000.0, "Meezan"),
        new SavingsAccount("SA-402", "Omar Farooq", 30000.0, "Allied", 0.06),
        new CurrentAccount("CA-403", "XYZ Corp", 15000.0, "Standard", 5000.0)};
    for (Account *acc : accounts)
    {
        acc->displayInfo();
        delete acc;
    }
    return 0;
}
