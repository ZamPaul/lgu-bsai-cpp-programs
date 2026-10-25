// ============================================================
//  Banking System – OEL CLO-6  |  Inheritance in OOP
//  Hierarchy: Account  →  BankAccount  →  SavingsAccount
//                                      →  CurrentAccount
// ============================================================

#include <iostream>
#include <string>
#include <iomanip>
#include <stdexcept>
using namespace std;

// ─────────────────────────────────────────────────────────────
//  UTILITY HELPER
// ─────────────────────────────────────────────────────────────
void printLine(char c = '-', int width = 52)
{
    cout << string(width, c) << "\n";
}

// ─────────────────────────────────────────────────────────────
//  BASE CLASS: Account
//  Holds the universal identity of any bank account.
//  Access: accountNumber, holderName → protected
//          (derived classes can read/write them directly)
// ─────────────────────────────────────────────────────────────
class Account
{
protected:
    string accountNumber;
    string holderName;

public:
    // Default constructor
    Account() : accountNumber("N/A"), holderName("Unknown") {}

    // Parameterized constructor
    Account(const string &accNum, const string &name)
        : accountNumber(accNum), holderName(name) {}

    // Virtual destructor – ensures correct cleanup through base pointer
    virtual ~Account() {}

    // Getters (read-only access from outside)
    string getAccountNumber() const { return accountNumber; }
    string getHolderName() const { return holderName; }

    // Virtual display – overridden at each level
    virtual void displayInfo() const
    {
        printLine();
        cout << "  Account Number : " << accountNumber << "\n";
        cout << "  Holder Name    : " << holderName << "\n";
    }
};

// ─────────────────────────────────────────────────────────────
//  LEVEL-1 DERIVED CLASS: BankAccount  (extends Account)
//  Adds financial data: balance and bank name.
//  Provides deposit / withdraw behaviour.
// ─────────────────────────────────────────────────────────────
class BankAccount : public Account
{
protected:
    double balance;
    string bankName;

public:
    // Default constructor – chains up to Account()
    BankAccount()
        : Account(), balance(0.0), bankName("Unknown Bank") {}

    // Parameterized constructor – chains up to Account(accNum, name)
    BankAccount(const string &accNum, const string &name,
                double bal, const string &bank)
        : Account(accNum, name), balance(bal), bankName(bank) {}

    virtual ~BankAccount() {}

    // ── Deposit ──────────────────────────────────────────────
    virtual void deposit(double amount)
    {
        if (amount <= 0)
            throw invalid_argument("Deposit amount must be positive.");
        balance += amount;
        cout << fixed << setprecision(2);
        cout << "  [+] Deposited  Rs. " << amount
             << "  |  New Balance: Rs. " << balance << "\n";
    }

    // ── Withdraw (base version – no overdraft) ────────────────
    virtual void withdraw(double amount)
    {
        if (amount <= 0)
            throw invalid_argument("Withdrawal amount must be positive.");
        if (amount > balance)
            throw runtime_error("Insufficient funds.");
        balance -= amount;
        cout << fixed << setprecision(2);
        cout << "  [-] Withdrawn  Rs. " << amount
             << "  |  New Balance: Rs. " << balance << "\n";
    }

    double getBalance() const { return balance; }

    // Overrides Account::displayInfo()
    virtual void displayInfo() const override
    {
        Account::displayInfo(); // reuse parent output
        cout << "  Bank Name      : " << bankName << "\n";
        cout << fixed << setprecision(2);
        cout << "  Balance        : Rs. " << balance << "\n";
    }
};

// ─────────────────────────────────────────────────────────────
//  LEVEL-2 DERIVED CLASS: SavingsAccount  (extends BankAccount)
//  Adds interest-rate logic. Suitable for long-term savings.
//  overdraft is NOT allowed.
// ─────────────────────────────────────────────────────────────
class SavingsAccount : public BankAccount
{
private:
    double interestRate; // annual rate, e.g. 0.07 = 7%

public:
    // Default constructor
    SavingsAccount()
        : BankAccount(), interestRate(0.05) {}

    // Parameterized constructor
    SavingsAccount(const string &accNum, const string &name,
                   double bal, const string &bank, double rate)
        : BankAccount(accNum, name, bal, bank), interestRate(rate) {}

    ~SavingsAccount() {}

    // ── Apply annual interest ─────────────────────────────────
    void applyInterest()
    {
        double interest = balance * interestRate;
        balance += interest;
        cout << fixed << setprecision(2);
        cout << "  [i] Interest applied @ "
             << (interestRate * 100) << "%"
             << "  |  Interest: Rs. " << interest
             << "  |  New Balance: Rs. " << balance << "\n";
    }

    double getInterestRate() const { return interestRate; }
    void setInterestRate(double rate)
    {
        if (rate < 0 || rate > 1)
            throw invalid_argument("Rate must be between 0 and 1.");
        interestRate = rate;
    }

    // Overrides BankAccount::displayInfo()
    virtual void displayInfo() const override
    {
        cout << "\n  *** SAVINGS ACCOUNT ***\n";
        BankAccount::displayInfo(); // reuse parent output
        cout << fixed << setprecision(2);
        cout << "  Interest Rate  : " << (interestRate * 100) << "% p.a.\n";
        printLine();
    }
};

// ─────────────────────────────────────────────────────────────
//  LEVEL-2 DERIVED CLASS: CurrentAccount  (extends BankAccount)
//  Adds overdraft facility. Suitable for businesses.
//  Balance may go negative up to –overdraftLimit.
// ─────────────────────────────────────────────────────────────
class CurrentAccount : public BankAccount
{
private:
    double overdraftLimit; // max negative balance allowed

public:
    // Default constructor
    CurrentAccount()
        : BankAccount(), overdraftLimit(0.0) {}

    // Parameterized constructor
    CurrentAccount(const string &accNum, const string &name,
                   double bal, const string &bank, double limit)
        : BankAccount(accNum, name, bal, bank), overdraftLimit(limit) {}

    ~CurrentAccount() {}

    // ── Overdraft check ───────────────────────────────────────
    bool checkOverdraft(double amount) const
    {
        return (balance - amount) >= -overdraftLimit;
    }

    // Overrides BankAccount::withdraw() to allow overdraft
    virtual void withdraw(double amount) override
    {
        if (amount <= 0)
            throw invalid_argument("Withdrawal amount must be positive.");
        if (!checkOverdraft(amount))
            throw runtime_error("Overdraft limit exceeded.");
        balance -= amount;
        cout << fixed << setprecision(2);
        cout << "  [-] Withdrawn  Rs. " << amount
             << "  |  New Balance: Rs. " << balance << "\n";
        if (balance < 0)
            cout << "  [!] Account is in overdraft by Rs. "
                 << (-balance) << "\n";
    }

    double getOverdraftLimit() const { return overdraftLimit; }

    // Overrides BankAccount::displayInfo()
    virtual void displayInfo() const override
    {
        cout << "\n  *** CURRENT ACCOUNT ***\n";
        BankAccount::displayInfo(); // reuse parent output
        cout << fixed << setprecision(2);
        cout << "  Overdraft Lmt  : Rs. " << overdraftLimit << "\n";
        cout << "  Available Bal  : Rs. "
             << (balance + overdraftLimit) << "\n";
        printLine();
    }
};

// ─────────────────────────────────────────────────────────────
//  MAIN – Demonstration driver
// ─────────────────────────────────────────────────────────────
int main()
{
    cout << fixed << setprecision(2);

    printLine('=');
    cout << "       BANKING SYSTEM – OOP INHERITANCE DEMO\n";
    printLine('=');

    // ── 1. Base class object ──────────────────────────────────
    cout << "\n[1] Base Account Object\n";
    Account baseAcc("ACC-000", "Generic User");
    baseAcc.displayInfo();
    printLine();

    // ── 2. BankAccount ───────────────────────────────────────
    cout << "\n[2] BankAccount Object\n";
    BankAccount bankAcc("BA-101", "Ali Hassan", 10000.0, "HBL");
    bankAcc.displayInfo();
    cout << "\n  Performing transactions:\n";
    try
    {
        bankAcc.deposit(2500.0);
        bankAcc.withdraw(1000.0);
        bankAcc.withdraw(15000.0); // should throw
    }
    catch (const exception &e)
    {
        cout << "  [ERROR] " << e.what() << "\n";
    }

    // ── 3. SavingsAccount ────────────────────────────────────
    cout << "\n[3] SavingsAccount Object\n";
    SavingsAccount savings("SA-202", "Fatima Malik",
                           50000.0, "MCB", 0.075);
    savings.displayInfo();
    cout << "\n  Performing transactions:\n";
    try
    {
        savings.deposit(5000.0);
        savings.applyInterest();
        savings.withdraw(3000.0);
    }
    catch (const exception &e)
    {
        cout << "  [ERROR] " << e.what() << "\n";
    }
    savings.displayInfo();

    // ── 4. CurrentAccount ────────────────────────────────────
    cout << "\n[4] CurrentAccount Object\n";
    CurrentAccount current("CA-303", "Zaid Enterprises",
                           20000.0, "UBL", 10000.0);
    current.displayInfo();
    cout << "\n  Performing transactions:\n";
    try
    {
        current.deposit(3000.0);
        current.withdraw(25000.0); // uses overdraft
        current.withdraw(10000.0); // should throw (limit exceeded)
    }
    catch (const exception &e)
    {
        cout << "  [ERROR] " << e.what() << "\n";
    }
    current.displayInfo();

    // ── 5. Polymorphism demo ──────────────────────────────────
    cout << "\n[5] Polymorphism – Base Pointer calling overridden displayInfo()\n";
    Account *accounts[] = {
        new BankAccount("BA-401", "Sana Javed", 8000.0, "Meezan"),
        new SavingsAccount("SA-402", "Omar Farooq", 30000.0, "Allied", 0.06),
        new CurrentAccount("CA-403", "XYZ Corp", 15000.0, "Standard", 5000.0)};
    for (Account *acc : accounts)
    {
        acc->displayInfo();
        delete acc;
    }

    printLine('=');
    cout << "  Program ended successfully.\n";
    printLine('=');

    return 0;
}