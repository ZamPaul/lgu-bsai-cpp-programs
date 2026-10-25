// Q19: Create a Shape base class with a virtual area() function. Derive Circle (radius) and Rectangle (length, width) from it. Write a function that takes a Shape pointer and prints the area. Demonstrate with both types.

#include <iostream>
#include <string>

using namespace std;

class Shape{
    public:
        virtual void area(){}
        virtual ~Shape() {}
};

class Circle : public Shape{
    private:
        int radius;
    public: 
        Circle(float r): radius(r) {}

        void area(){
            cout << "Area of circle: " << 3.142*radius*radius << endl;
        }
};

class Rectangle : public Shape{
    private:
        int length;
        int width;
    public:     
        Rectangle(float l, float w): length(l), width(w) {}

        void area(){
            cout << "Area of rectangle: " << length*width << endl;
        }
};


int main(){
    Shape *shapes[2];
    Circle c(12.5);
    Rectangle r(13.4,15.6);

    shapes[0] = &c;
    shapes[1] = &r;

    (shapes + 0)->area();
    (shapes + 1)->area();

    return 0;
}