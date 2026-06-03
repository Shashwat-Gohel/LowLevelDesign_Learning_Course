//LLD has three kinds of relations : 1. Is-A : Inheritance
                                //   2. Has-A : Composition/ Aggregatio
                                //   2. Uses-A : Association
#include <iostream>
using namespace std;
class Teacher{
    public:
        string name;
};
class Student{
    public: 
        string name;
        void studyWith(Teacher& teacher){
            cout<<"studying with  "<<teacher.name; 
        }
};
int main() {
    
    return 0;
}

// Teacher can exist independentaly, Student can exist independantly , 
// no ownership , independant Lifecycles 