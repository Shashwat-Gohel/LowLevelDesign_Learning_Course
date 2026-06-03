#include <iostream>
#include <vector>
using namespace std;
class Employee{
    public: 
    string name;
};
class Department{
    private:
        vector<Employee*> employee;
    public:
        void addEmployee(Employee* emp){
            employee.push_back(emp);
        }
};
int main() {
    return 0;
}
//Employee created outside
// Department stores reference/pointer