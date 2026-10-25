#include <iostream>
using namespace std;

class Vehicle
{
public:
    virtual void start() = 0;
    virtual ~Vehicle() {}
};

class Car : public Vehicle
{
public:
    void start() override
    {
        cout << "Car starts with key ignition." << endl;
    }
};

class Bike : public Vehicle
{
public:
    void start() override { cout << "Bike starts with self-start button." << endl; }
};

int main()
{
    Vehicle *vehicles[] = {new Car(), new Bike()};
    for (int i = 0; i < 2; i++)
        vehicles[i]->start();
    return 0;
}