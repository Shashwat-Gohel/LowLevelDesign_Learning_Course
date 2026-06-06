#include <iostream>
using namespace std;
class Vehicles{
    public:
    virtual void deliver() = 0;
    virtual ~Vehicles() = default;
};
class Bike : public Vehicles{
    public:
    void deliver() override{
        cout<<"Food is out for delivery on Bike"<<endl;
    }
};
class Car : public Vehicles{
    public:
    void deliver() override{
        cout<<"Food is out for delivery on Car"<<endl;
    }
};
class Scooter : public Vehicles{
    public:
    void deliver() override{
        cout<<"Food is out for delivery on Scooter"<<endl;
    }
};
class VehicleFactory{
    public:
    static Vehicles* startdelivery(string type){
        if(type == "Bike"){
            return new Bike();
        }
        if(type == "Car"){
            return new Car();
        }
        if(type == "Scooter"){
            return new Scooter();
        }
        return nullptr;
    }
};
int main() {
    Vehicles* vehicle = VehicleFactory::startdelivery("Bike");
    vehicle->deliver();
    return 0;
}