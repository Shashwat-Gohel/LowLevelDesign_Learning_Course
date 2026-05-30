#include <iostream>
using namespace std;
// Use of Public and private access modifier
class BankAccount{
    private:
        double balance;
    public:
        BankAccount(){
            balance = 0;
        }
        void deposit(double amount){
            balance+=amount;
        }
        double getBalance(){
            return balance;
        }
};
int main() {
    BankAccount acc;
    acc.deposit(3000);
    cout << "Balance: " << acc.getBalance() << endl;
    return 0;
}