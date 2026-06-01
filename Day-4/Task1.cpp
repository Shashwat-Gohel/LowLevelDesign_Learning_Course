#include <iostream>
using namespace std;
class Animal{
    public: 
        string name;
        virtual void makesound(){
            cout<<"Animal Makes Sound";
        }
};
class Dog : public Animal{
    public: 
        void makesound() override{
            cout<<"Barking....";
        }
};
class Cat : public Animal{
    public: 
        void makesound() override{
            cout<<"Meows....";
        }
};
class Cow : public Animal{
    public: 
        void makesound() override{
            cout<<"Moos....";
        }
};
int main() {
    Animal* animal;
    animal = new Dog();
    animal->makesound();
    animal = new Cat();
    animal->makesound();
    animal = new Cow();
    animal->makesound();
    return 0;
}