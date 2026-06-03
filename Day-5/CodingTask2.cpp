#include <iostream>
using namespace std;
class Shape{
    public:
        virtual void calculateArea() = 0;
};
class circle : public Shape{
    private: 
        double radius;
    public:
        circle(double r){
            radius = r;
        } 
        void calculateArea() override{
            cout<<"Calculating Circle Area : " << 3.14*radius*radius<<" cm^2"<<endl;
        }
};
class rectangle : public Shape {
private:
    double length;
    double breadth;

public:
    rectangle(double l, double b) {
        length = l;
        breadth = b;
    }
    void calculateArea() override {
        cout << "Calculating Rectangle Area : "<< length * breadth<< " cm^2" << endl;
    }
};
class square : public Shape{
    private: 
        double length;
    public: 
        square(double r){
            length = r;
        }
        void calculateArea() override{
            cout<<"Calculating Square Area : "<< length*length <<" cm^2"<<endl;
        }
};
int main() {
    Shape* shape;
    shape = new circle(4);
    shape->calculateArea();
    shape = new rectangle(4,6);
    shape->calculateArea();
    shape = new square(7);
    shape->calculateArea();
    return 0;
}