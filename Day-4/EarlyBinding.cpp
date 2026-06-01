#include <iostream>
using namespace std;
class Employee{
    public:
        void work(){
            cout<<"Working";
        }
};
class Developer : public Employee{
    public:
        void work(){
            cout<<"Writing Code";
        }
};
int main() {
    Employee* emp = new Developer();
    emp->work();
    return 0;
}
// This is called:
// Early Binding
// Static Binding

