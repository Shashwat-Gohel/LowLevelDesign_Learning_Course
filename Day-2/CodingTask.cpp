#include <iostream>
using namespace std;
class BankAccount{
    private:
        int balance;
    public:
        BankAccount(){
            balance = 0;
        }
        void depositAmount(int amount){
            balance +=amount;
        }
        void withdrawAmount(int amount){
            if(amount <= balance){
                balance -=amount;
            }
            else{
                cout<<"Insufficient Funds \n";
            }
        }
        int getBalance(){
            return balance;
        }
};
int main() {
    BankAccount acc1;
    acc1.depositAmount(10000);
    acc1.withdrawAmount(40000);
    cout<<"Total Balance Left : " <<acc1.getBalance()<<endl;
    return 0;
}