// class Worker
// {
// public:
//     virtual void work() = 0;
//     virtual void eat() = 0;
// };
// Refactor this code so that there is no ISP violation.

#include <iostream>
using namespace std;
class Workable {
    public:
    virtual void work() = 0;
};
class Eatable{
    public:
    virtual void eat() = 0;
};
class humanWorkers : public Workable, public Eatable{
    public:
    void work() override{
        cout<<"Human Worker is Working..."<<endl;
    }
    void eat() override{
        cout<<"Human Working is having Food..."<<endl;
    }
};
class RobotWorkers : public Workable{
    public:
    void work() override{
        cout<<"Robot Workers are Working..."<<endl;
    }
};
void humanwork(humanWorkers* h1){
    h1->work();
    h1->eat();
}
void robowork(RobotWorkers* r1){
    r1->work();
}
int main() {
    humanWorkers* h1 = new humanWorkers();
    humanwork(h1);
    RobotWorkers* r1 = new RobotWorkers();
    robowork(r1);
    return 0;
}