#include <iostream>
using namespace std;

// Method Overriding: 
// Modifing the function by teh child which was defined by teh parent class. 
class Animal{
    public:
        void sound(){
            cout<<"Animal Makes Sound";
        }
};
class Dog:public Animal{
    public:
        void sound(){
            cout<<"Barking";
        }
};

int main() {
    Dog d1;
    d1.sound();
    return 0;
}