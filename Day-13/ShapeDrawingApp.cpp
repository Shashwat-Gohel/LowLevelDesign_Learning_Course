#include <iostream>
using namespace std;
class ShapeApp{
    public:
    virtual void draw() = 0;
    virtual ~ShapeApp()= default;
};
class Circle:public ShapeApp{
    public:
    void draw() override{
        cout<<"Drwaing the Shape Circle"<<endl;
    }
};
class Square:public ShapeApp{
    public:
    void draw() override{
        cout<<"Drwaing the Shape Square"<<endl;
    }
};
class Rectangle:public ShapeApp{
    public:
    void draw() override{
        cout<<"Drwaing the Shape Rectangle"<<endl;
    }
};
class ShapeFactory{
    public:
    static ShapeApp* drawShape(string type){
        if(type == "Circle"){
            return new Circle();
        }
        if(type == "Square"){
            return new Square();
        }
        if(type == "Rectangel"){
            return new Rectangle();
        }
        return nullptr;
    }
};

int main() {
    ShapeApp* shape = ShapeFactory::drawShape("Square");
    shape->draw();
    return 0;
}