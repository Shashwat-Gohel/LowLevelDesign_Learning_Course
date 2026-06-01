#include <iostream>
using namespace std;
class Animal{
    public:
        string name;
        void makesound(){
            cout<<"Animal Makes Sound";
        }
};
class Dog : public Animal{
    public: 
        void makesound(){
            cout<<"Barking";
        }
};

int main() {
    Dog d1;
    d1.name = "Tommy";
    d1.makesound();
    return 0;
}