#include<iostream>
using namespace std;

class Car{
    public:
        string brand;
        string model;
        int price;
    Car(string b, string m, int p){
        brand = b;
        model = m;
        price = p;
    }
    void display(){
        cout << "Brand : " << brand << endl;
        cout << "Model : " << model << endl;
        cout << "Price : " << price << endl;
    }
};

class BankAccount{
    private:
        double balance;
    public:
        BankAccount(){
            balance = 0;
        }
        void deposit(double amount){
            balance = balance + amount;
        }
        void withdraw(double amount){
            balance = balance-amount;
        }
        double getBalance(){
            return balance;
        }
};
int main(){
    Car c1("BMW" , "M5" , 5000000);
    c1.display();

    BankAccount Acc1;
    Acc1.deposit(50000);
    cout<<"Current Balance : "<<Acc1.getBalance()<<endl;
    Acc1.withdraw(2000);
    cout<<"Current Balance : "<<Acc1.getBalance()<<endl;
    return 0;
}   
