#include <iostream>
using namespace std;

class Employee{
    protected:
        int salary;
    public:
        string name;
        void work(){
            cout<<"Working";
        }
};
class Developer : public Employee{
    public: 
        string promgrammingLanguage;
        void work(){
            cout<<"Writing Code";
        }
};
class Manager : public Employee{
    public: 
        int TeamSize;
        void work(){
            cout<<"Managing Teams";
        }
};
class Tester : public Employee{
    public: 
        int BugsFound;
        void work(){
            cout<<"Testing and Finding Bugs";
        }
};
int main() {
    Developer d1;
    d1.work();
    return 0;
}