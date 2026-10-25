#include <iostream>
#include <string>
using namespace std;

class Product
{
private:
    int productID;
    string productName;
    double price;

public:
    // ── Default Constructor
    Product()
    {
        productID = 0;
        productName = "Unknown";
        price = 0.0;
    }

    // ── Parameterized Constructor 
    Product(int id, string name, double p)
    {
        productID = id;
        productName = name;
        setPrice(p); // use setter so validation runs
    }

    // ── Getters 
    int getProductID() { return productID; }
    string getProductName() { return productName; }
    double getPrice() { return price; }

    // ── Setters with Validation
    void setProductID(int id)
    {
        if (id > 0)
            productID = id;
        else
            cout << "Error: Product ID must be positive." << endl;
    }

    void setProductName(string name)
    {
        if (!name.empty())
            productName = name;
        else
            cout << "Error: Product name cannot be empty." << endl;
    }

    void setPrice(double p)
    {
        if (p >= 0)
            price = p;
        else
            cout << "Error: Price cannot be negative." << endl;
    }

    // ── Display Function 
    void displayProduct()
    {
        cout << "Product ID   : " << productID << endl;
        cout << "Product Name : " << productName << endl;
        cout << "Price (PKR)  : " << price << endl;
        cout << "----------------------------" << endl;
    }
};


int main()
{
    // Object created using default constructor
    Product p1;
    cout << "Product 1 (Default Constructor):" << endl;
    p1.displayProduct();

    // Set values using setters
    p1.setProductID(101);
    p1.setProductName("Samsung Galaxy A15");
    p1.setPrice(45000.0);

    cout << "Product 1 (After Using Setters):" << endl;
    p1.displayProduct();

    // Object created using parameterized constructor
    Product p2(102, "iPhone 15", 320000.0);
    cout << "Product 2 (Parameterized Constructor):" << endl;
    p2.displayProduct();

    // Modify price using setter
    p2.setPrice(310000.0);
    cout << "Product 2 (After Price Update):" << endl;
    p2.displayProduct();

    // Attempting to set a negative price (validation test)
    cout << "Attempting to set negative price on p2:" << endl;
    p2.setPrice(-5000.0); // Should print an error

    // Display individual fields using getters
    cout << "Accessing via Getters:" << endl;
    cout << "ID   = " << p2.getProductID() << endl;
    cout << "Name = " << p2.getProductName() << endl;
    cout << "Price= " << p2.getPrice() << endl;

    return 0;
}
