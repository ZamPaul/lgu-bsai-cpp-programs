#include <iostream>
#include <string>
using namespace std;

class Rectangle{
    private:
        float length;
        float width;
        float perimeter;
        float area;
    
    public:
        Rectangle(float length, float width){
            this->length = length;
            this->width = width;
        }

        float calculateArea(){
            this->area = length*width;
            return area;
        }

        float calculatePerimeter(){
            this->perimeter = length*2+width*2;
            return perimeter;
        }

        void display(){
            cout << "Length: " << length << endl;
            cout << "Width: " << width << endl;
            cout << "Perimeter of rectangle : " << calculatePerimeter() << endl;
            cout << "Area of rectangle: " <<  calculateArea() << endl;
        }
};

int main(){
    Rectangle r1(12.20, 15.60);

    cout << "Details of the Rectangle : " << endl;
    r1.display();

    return 0;
}

