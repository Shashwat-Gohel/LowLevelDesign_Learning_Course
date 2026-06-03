#include <iostream>
using namespace std;
class Engine{
    public:
        void start(){
            cout<<"engine Starting";
        }
};
class Car{
    private: 
        Engine engine;
    public:
        void startCar(){
        cout << "Car Starting" << endl;
        engine.start();
    }
};
int main() {
    return 0;
}