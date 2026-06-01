#include <iostream>
using namespace std;

class Student{
    private:
        int age;
    public:
        Student(){
            age = 0;
        }
        void setAge(int a){
            if(a>0 ){
                age = a;
            }
        }
        int getAge(){
            return age;
        }
};
int main() {
    Student s1;
    s1.setAge(80);
    cout<<"Age of the Student is : "<<s1.getAge()<<endl; 
    return 0;
}