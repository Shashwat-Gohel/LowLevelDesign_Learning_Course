// class Employee
// {
// public:
//     void calculateSalary();
//     void saveToDB();
//     void sendEmail();
// };
// Coding Task Refactor this so that no SRP is violated
#include <iostream>
#include <string>
using namespace std;

// Entity Class
class Employee
{
private:
    string name;
    string surname;
    int baseSalary;
    int bonus;

public:
    Employee(string n, string s, int salary, int b)
    {
        name = n;
        surname = s;
        baseSalary = salary;
        bonus = b;
    }

    string getName()
    {
        return name;
    }

    string getSurname()
    {
        return surname;
    }

    int getBaseSalary()
    {
        return baseSalary;
    }

    int getBonus()
    {
        return bonus;
    }
};

// Salary Responsibility
class SalaryService
{
public:
    int calculateSalary(Employee &emp)
    {
        return emp.getBaseSalary() + emp.getBonus();
    }
};

// Database Responsibility
class EmployeeRepository
{
public:
    void save(Employee &emp)
    {
        cout << "Saving Employee to Database..." << endl;
        cout << "Employee: "
             << emp.getName()
             << " "
             << emp.getSurname()
             << endl;
    }
};

// Notification Responsibility
class NotificationService
{
public:
    void sendEmail(Employee &emp)
    {
        cout << "Sending Email to "
             << emp.getName()
             << " "
             << emp.getSurname()
             << endl;
    }
};

// Presentation Responsibility
class EmployeePrinter
{
public:
    void print(Employee &emp)
    {
        cout << "\nEmployee Details" << endl;
        cout << "Name    : " << emp.getName() << endl;
        cout << "Surname : " << emp.getSurname() << endl;
    }
};

int main()
{
    Employee emp("Shashwat", "Gohel", 40000, 10000);

    EmployeePrinter printer;
    printer.print(emp);

    SalaryService salaryService;
    cout << "Total Salary : "
         << salaryService.calculateSalary(emp)
         << endl;

    EmployeeRepository repository;
    repository.save(emp);

    NotificationService notification;
    notification.sendEmail(emp);

    return 0;
}