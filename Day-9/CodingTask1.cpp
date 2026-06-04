// class Bird{
// public:
//     virtual void fly(){
//         cout<<"Flying";
//     }
// };
// class Penguin : public Bird{
// public:
//     void fly() override{
//         throw exception();
//     }
// };
// Reactor this code so that the LSP does not Break
#include<iostream>
using namespace std;
class Bird{
    public:
        virtual ~Bird() = default;
};
class FlyingBirds : public Bird{
    public:
        virtual void fly() {
            cout<<"Birds Can Fly";
        }
};
class Sparrow : public FlyingBirds{
    public:
        void fly() override{
            cout<<"Flying"<<endl;
        }
};
class Penguin : public Bird
{
};

int main(){
    FlyingBirds* Bird = new Sparrow();
    Bird->fly();
    return 0;
}
