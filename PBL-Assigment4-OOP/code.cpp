/*
 * PBL – Smart Banking Management System
 * CLO-2: Inheritance in C++
 * Roll No: 27
 */

#include <iostream>
#include <cstring>
using namespace std;

// ─────────────────────────────────────────────────────────
// BASE CLASS: Person
// ─────────────────────────────────────────────────────────
class Person
{
protected:
    char name[50];
    int age;
    char gender[10];
    char address[100];
    char contactNumber[15];

public:
    Person()
    {
        name[0] = age = 0;
        gender[0] = address[0] = contactNumber[0] = '\0';
    }

    Person(const char *n, int a, const char *g,
           const char *addr, const char *contact)
        : age(a)
    {
        strcpy(name, n);
        strcpy(gender, g);
        strcpy(address, addr);
        strcpy(contactNumber, contact);
    }

    void inputData()
    {
        cout << "  Name          : ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "  Age           : ";
        cin >> age;
        cout << "  Gender        : ";
        cin >> gender;
        cin.ignore();
        cout << "  Address       : ";
        cin.getline(address, 100);
        cout << "  Contact No.   : ";
        cin >> contactNumber;
    }

    virtual void displayData() const
    {
        cout << "  Name          : " << name << "\n";
        cout << "  Age           : " << age << "\n";
        cout << "  Gender        : " << gender << "\n";
        cout << "  Address       : " << address << "\n";
        cout << "  Contact No.   : " << contactNumber << "\n";
    }

    void updateInfo()
    {
        cout << "\n--- Update Personal Info ---\n";
        inputData();
    }

    const char *getName() const { return name; }
    virtual ~Person() {}
};

// ─────────────────────────────────────────────────────────
// DERIVED CLASS 1: Customer  (inherits Person)
// ─────────────────────────────────────────────────────────
class Customer : public Person
{
    char accountNumber[20];
    char accountType[10]; // "Saving" | "Current"
    double balance;

public:
    Customer() : Person(), balance(0)
    {
        accountNumber[0] = accountType[0] = '\0';
    }

    Customer(const char *n, int a, const char *g,
             const char *addr, const char *contact,
             const char *accNum, const char *accType, double bal)
        : Person(n, a, g, addr, contact), balance(bal)
    {
        strcpy(accountNumber, accNum);
        strcpy(accountType, accType);
    }

    void inputData()
    {
        Person::inputData();
        cout << "  Account No.   : ";
        cin >> accountNumber;
        cout << "  Account Type  : ";
        cin >> accountType;
        cout << "  Initial Bal.  : ";
        cin >> balance;
    }

    void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "  Invalid amount!\n";
            return;
        }
        balance += amount;
        cout << "  Deposited Rs. " << amount
             << "  |  New Balance: Rs. " << balance << "\n";
    }

    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "  Invalid amount!\n";
            return;
        }
        if (amount > balance)
        {
            cout << "  Insufficient balance!\n";
            return;
        }
        balance -= amount;
        cout << "  Withdrawn Rs. " << amount
             << "  |  New Balance: Rs. " << balance << "\n";
    }

    void checkBalance() const
    {
        cout << "  Account: " << accountNumber
             << "  Balance: Rs. " << balance << "\n";
    }

    void displayData() const override
    {
        cout << "\n====== Customer Record ======\n";
        Person::displayData();
        cout << "  Account No.   : " << accountNumber << "\n";
        cout << "  Account Type  : " << accountType << "\n";
        cout << "  Balance       : Rs. " << balance << "\n";
    }

    const char *getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
};

// ─────────────────────────────────────────────────────────
// DERIVED CLASS 2: Employee  (inherits Person)
// ─────────────────────────────────────────────────────────
class Employee : public Person
{
protected:
    char employeeID[15];
    char branchName[50];
    double salary;

public:
    Employee() : Person(), salary(0)
    {
        employeeID[0] = branchName[0] = '\0';
    }

    Employee(const char *n, int a, const char *g,
             const char *addr, const char *contact,
             const char *eid, const char *branch, double sal)
        : Person(n, a, g, addr, contact), salary(sal)
    {
        strcpy(employeeID, eid);
        strcpy(branchName, branch);
    }

    void inputData()
    {
        Person::inputData();
        cout << "  Employee ID   : ";
        cin >> employeeID;
        cout << "  Branch Name   : ";
        cin.ignore();
        cin.getline(branchName, 50);
        cout << "  Salary        : ";
        cin >> salary;
    }

    double calculateSalary() const { return salary; }

    void displayData() const override
    {
        cout << "\n====== Employee Record ======\n";
        Person::displayData();
        cout << "  Employee ID   : " << employeeID << "\n";
        cout << "  Branch Name   : " << branchName << "\n";
        cout << "  Salary        : Rs. " << salary << "\n";
    }

    const char *getEmployeeID() const { return employeeID; }
};

// ─────────────────────────────────────────────────────────
// DERIVED CLASS 3: Manager  (inherits Employee)
// ─────────────────────────────────────────────────────────
class Manager : public Employee
{
    char department[50];
    int numManaged;

public:
    Manager() : Employee(), numManaged(0) { department[0] = '\0'; }

    Manager(const char *n, int a, const char *g,
            const char *addr, const char *contact,
            const char *eid, const char *branch, double sal,
            const char *dept, int num)
        : Employee(n, a, g, addr, contact, eid, branch, sal),
          numManaged(num)
    {
        strcpy(department, dept);
    }

    void inputData()
    {
        Employee::inputData();
        cout << "  Department    : ";
        cin.ignore();
        cin.getline(department, 50);
        cout << "  Employees Mgd : ";
        cin >> numManaged;
    }

    void generateReport() const
    {
        cout << "\n--- Manager Report ---\n";
        cout << "  Manager : " << name << "\n";
        cout << "  Dept.   : " << department << "\n";
        cout << "  Branch  : " << branchName << "\n";
        cout << "  Staff   : " << numManaged << " employees\n";
    }

    void approveTransaction() const
    {
        cout << "  Transaction approved by Manager " << name << "\n";
    }

    void displayData() const override
    {
        cout << "\n====== Manager Record ======\n";
        Employee::displayData();
        cout << "  Department    : " << department << "\n";
        cout << "  Employees Mgd : " << numManaged << "\n";
    }
};

// ─────────────────────────────────────────────────────────
// DERIVED CLASS 4: Clerk  (inherits Employee)
// ─────────────────────────────────────────────────────────
class Clerk : public Employee
{
    int counterNumber;
    double workingHours;

public:
    Clerk() : Employee(), counterNumber(0), workingHours(0) {}

    Clerk(const char *n, int a, const char *g,
          const char *addr, const char *contact,
          const char *eid, const char *branch, double sal,
          int counter, double hours)
        : Employee(n, a, g, addr, contact, eid, branch, sal),
          counterNumber(counter), workingHours(hours) {}

    void inputData()
    {
        Employee::inputData();
        cout << "  Counter No.   : ";
        cin >> counterNumber;
        cout << "  Working Hours : ";
        cin >> workingHours;
    }

    void processTransaction() const
    {
        cout << "  Transaction processed at Counter-" << counterNumber
             << " by Clerk " << name << "\n";
    }

    void updateAccountRecord() const
    {
        cout << "  Account record updated by Clerk " << name << "\n";
    }

    void displayData() const override
    {
        cout << "\n====== Clerk Record ======\n";
        Employee::displayData();
        cout << "  Counter No.   : " << counterNumber << "\n";
        cout << "  Working Hours : " << workingHours << " hrs/day\n";
    }
};

// ─────────────────────────────────────────────────────────
// ARRAY STORAGE (no STL)
// ─────────────────────────────────────────────────────────
const int MAX = 50;
Customer customers[MAX];
Manager managers[MAX];
Clerk clerks[MAX];
int custCount = 0, mgrCount = 0, clrkCount = 0;

// ── helper: find customer by account number ──
int findCustomer(const char *accNum)
{
    for (int i = 0; i < custCount; i++)
        if (strcmp(customers[i].getAccountNumber(), accNum) == 0)
            return i;
    return -1;
}

// ── helper: find employee (manager/clerk) by ID ──
int findManager(const char *eid)
{
    for (int i = 0; i < mgrCount; i++)
        if (strcmp(managers[i].getEmployeeID(), eid) == 0)
            return i;
    return -1;
}
int findClerk(const char *eid)
{
    for (int i = 0; i < clrkCount; i++)
        if (strcmp(clerks[i].getEmployeeID(), eid) == 0)
            return i;
    return -1;
}

// ─────────────────────────────────────────────────────────
// REPORT GENERATION
// ─────────────────────────────────────────────────────────
void generateBankReport()
{
    double totalBalance = 0;
    for (int i = 0; i < custCount; i++)
        totalBalance += customers[i].getBalance();
    cout << "\n========== BANK REPORT ==========\n";
    cout << "  Total Customers   : " << custCount << "\n";
    cout << "  Total Managers    : " << mgrCount << "\n";
    cout << "  Total Clerks      : " << clrkCount << "\n";
    cout << "  Total Bank Balance: Rs. " << totalBalance << "\n";
    cout << "=================================\n";
}

// ─────────────────────────────────────────────────────────
// MENU-DRIVEN MAIN
// ─────────────────────────────────────────────────────────
int main()
{
    int choice;
    do
    {
        cout << "\n========== SMART BANK SYSTEM ==========\n";
        cout << "  1.  Add Customer\n";
        cout << "  2.  Add Manager\n";
        cout << "  3.  Add Clerk\n";
        cout << "  4.  Display All Customers\n";
        cout << "  5.  Display All Managers\n";
        cout << "  6.  Display All Clerks\n";
        cout << "  7.  Deposit Amount\n";
        cout << "  8.  Withdraw Amount\n";
        cout << "  9.  Check Balance\n";
        cout << "  10. Search Customer (Account No.)\n";
        cout << "  11. Search Employee (Employee ID)\n";
        cout << "  12. Update Customer Info\n";
        cout << "  13. Approve Transaction (Manager)\n";
        cout << "  14. Process Transaction (Clerk)\n";
        cout << "  15. Generate Bank Report\n";
        cout << "  0.  Exit\n";
        cout << "  Choice: ";
        cin >> choice;

        char accNum[20], eid[15];
        double amount;
        int idx;

        switch (choice)
        {
        case 1:
            if (custCount >= MAX)
            {
                cout << "Storage full!\n";
                break;
            }
            cout << "\n--- Add Customer ---\n";
            customers[custCount++].inputData();
            cout << "  Customer added.\n";
            break;

        case 2:
            if (mgrCount >= MAX)
            {
                cout << "Storage full!\n";
                break;
            }
            cout << "\n--- Add Manager ---\n";
            managers[mgrCount++].inputData();
            cout << "  Manager added.\n";
            break;

        case 3:
            if (clrkCount >= MAX)
            {
                cout << "Storage full!\n";
                break;
            }
            cout << "\n--- Add Clerk ---\n";
            clerks[clrkCount++].inputData();
            cout << "  Clerk added.\n";
            break;

        case 4:
            if (custCount == 0)
            {
                cout << "No customers.\n";
                break;
            }
            for (int i = 0; i < custCount; i++)
                customers[i].displayData();
            break;

        case 5:
            if (mgrCount == 0)
            {
                cout << "No managers.\n";
                break;
            }
            for (int i = 0; i < mgrCount; i++)
                managers[i].displayData();
            break;

        case 6:
            if (clrkCount == 0)
            {
                cout << "No clerks.\n";
                break;
            }
            for (int i = 0; i < clrkCount; i++)
                clerks[i].displayData();
            break;

        case 7:
            cout << "  Account No.: ";
            cin >> accNum;
            idx = findCustomer(accNum);
            if (idx == -1)
            {
                cout << "Not found.\n";
                break;
            }
            cout << "  Amount: ";
            cin >> amount;
            customers[idx].deposit(amount);
            break;

        case 8:
            cout << "  Account No.: ";
            cin >> accNum;
            idx = findCustomer(accNum);
            if (idx == -1)
            {
                cout << "Not found.\n";
                break;
            }
            cout << "  Amount: ";
            cin >> amount;
            customers[idx].withdraw(amount);
            break;

        case 9:
            cout << "  Account No.: ";
            cin >> accNum;
            idx = findCustomer(accNum);
            if (idx == -1)
            {
                cout << "Not found.\n";
                break;
            }
            customers[idx].checkBalance();
            break;

        case 10:
            cout << "  Account No.: ";
            cin >> accNum;
            idx = findCustomer(accNum);
            if (idx == -1)
            {
                cout << "Not found.\n";
                break;
            }
            customers[idx].displayData();
            break;

        case 11:
            cout << "  Employee ID: ";
            cin >> eid;
            idx = findManager(eid);
            if (idx != -1)
            {
                managers[idx].displayData();
                break;
            }
            idx = findClerk(eid);
            if (idx != -1)
            {
                clerks[idx].displayData();
                break;
            }
            cout << "Employee not found.\n";
            break;

        case 12:
            cout << "  Account No.: ";
            cin >> accNum;
            idx = findCustomer(accNum);
            if (idx == -1)
            {
                cout << "Not found.\n";
                break;
            }
            customers[idx].updateInfo();
            break;

        case 13:
            if (mgrCount == 0)
            {
                cout << "No managers available.\n";
                break;
            }
            managers[0].approveTransaction();
            break;

        case 14:
            if (clrkCount == 0)
            {
                cout << "No clerks available.\n";
                break;
            }
            clerks[0].processTransaction();
            break;

        case 15:
            generateBankReport();
            break;

        case 0:
            cout << "  Exiting... Goodbye!\n";
            break;

        default:
            cout << "  Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
