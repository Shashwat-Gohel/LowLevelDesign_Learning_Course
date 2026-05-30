#include <iostream>
using namespace std;

// Class
class Student{
    public:
        string name;
        int age;
};

// Class + Constructor
class Student{
    public:
        string name;
        int age;
    Student(){
        name = "unknown";
        age = 0;
    }
};
//parameterized Constructor
class Student{
    public:
        string name;
        int age;
    Student(string n, int a){
        name=n;
        age = a;
    }
};

// Constructor Overloading
class Student{
    public:
        string name;
        int age;
    Student(){
        name = "Unknown";
        age = 0;
    }
    Student(string n){
        name = n;
        age = 0;
    }
    Student(string n, int a){
        name = n;
        age = a;
    }
};

int main() {
    //Object formation
    Student s1;
    s1.name="Shashwat";
    s1.age=20;
    cout<<s1.name<<endl;
    cout<<s1.age<<endl;

    //2 Types of object formation 
    // a. Stack Method:
    Student s2;

    //b. Heap Method
    Student* s3 = new Student();
    //heap method objects need to be 
}