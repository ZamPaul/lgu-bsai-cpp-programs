#include <iostream>
#include <string>
using namespace std;

class Book{
    private:
        int price;
        string title;
    
    public:
        Book(){
            cout << "Default constructor is called\n";
        }

        Book(int price, string title){
            this->price = price;
            this->title = title;
        }

        void display(){
            cout << "Title of the book: " << title << endl;
            cout << "Price of the book: " << price << endl;
        }
};

int main(){
    // Book b1(5000, "Knowlegable Farees");
    Book b1;
    Book b2(4000, "Wisdom of Atta");

    cout << "Details of constructor one: " << endl;
    b1.display();

    cout << "Details of constructor two: " << endl;
    b2.display();

    return 0;
}

