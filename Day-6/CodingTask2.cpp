#include <iostream>
using namespace std;
class Engine{
    public:
        void engineStart(){
            cout<<"Engine Starting .."<<endl;
        }
};
class Car{
    private:
        Engine engine;
    public:
        void StartCar(){
            engine.engineStart();
            cout<<"Car Starting..."<<endl;
        }

};
int main() {
    Car car;
    car.StartCar();
    return 0;
}