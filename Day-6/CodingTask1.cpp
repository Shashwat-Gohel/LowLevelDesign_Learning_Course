#include <iostream>
#include <vector>
using namespace std;
class Employee{
    private: 
    int employeeId;
    string name;
    public: 
    Employee(int id, string n ){
        employeeId = id;
        name = n;
    }
    void Display(){
        cout<<"EmployeeId : " <<employeeId<<endl;
        cout<<"Employee Name : " <<name<<endl;
    }
};
class Department{
    private:
        vector<Employee*> employee;
        string nameofDept;
    public:
        Department(string n){
            nameofDept = n;
        }
        void addEmployee(Employee* emp){
            employee.push_back(emp);
        }
        void DisplayEmployee(){
            cout<<"\nDepartment: "<<nameofDept<<endl;
            for (Employee* emp : employee){
                emp->Display();
            }
        }
};
int main() {

    Employee e1(101, "Shashwat");
    Employee e2(102, "Rahul");
    Employee e3(103, "Priya");

    Department cse("Computer Science");
    cse.addEmployee(&e1);
    cse.addEmployee(&e2);
    cse.addEmployee(&e3);

    cse.DisplayEmployee();

    return 0;
}