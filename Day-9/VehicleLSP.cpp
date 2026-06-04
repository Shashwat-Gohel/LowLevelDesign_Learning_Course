#include <iostream>
using namespace std;
class Vehicle{
    public:
    virtual void move() = 0;
    virtual ~Vehicle() = default;
};
class EngineVehicle : public Vehicle{
    public:
    virtual void startEngine() = 0;
};
class Car : public EngineVehicle{
    public:
    void startEngine() override{
        cout<<"Starting the Car Engine...."<<endl;
    }
    void move() override {
        cout << "Car is moving..." << endl;
    }
};
class Bike : public EngineVehicle{
    public:
    void startEngine() override{
        cout<<"starting the Bike Engine...."<<endl;
    }
    void move() override {
        cout << "Bike is moving..." << endl;
    }
};
class Bicycle : public Vehicle{
    public:
    void move() override{
        cout<<"Starting to ride the Bicycle...."<<endl;
    }
};
void run(EngineVehicle* e1)
{
    e1->startEngine();
    e1->move();
}
int main() {
    EngineVehicle* car = new Car();
    EngineVehicle* bike = new Bike();
    run(car);
    run(bike);
    Vehicle* bicycle = new Bicycle();
    bicycle->move();
    return 0;
}