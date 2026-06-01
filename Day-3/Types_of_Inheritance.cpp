#include <iostream>
using namespace std;

// Base Class
class Vehicle{
public:
    string vehicleNumber;
};

// Single Inheritance
class Car : public Vehicle{
public:
    int seats;
};

// Multilevel Inheritance
class ElectricCar : public Car{
public:
    string transmissionType; // Automatic or Manual
};

// Hierarchical Inheritance
class Truck : public Vehicle{
public:
    int capacity;
};

class TwoWheeler : public Vehicle{
public:
    string company;
};
int main(){
    return 0;
}