#include <iostream>
using namespace std;
class Payment{
    public:
    virtual void pay(double amount) = 0;
    virtual ~Payment() =default;
};
class PaymentProcess{
    private:
    Payment* payment;
    public:
    PaymentProcess(Payment* p){
        payment = p;
    }
    void processPayment(double amount){
        payment->pay(amount);
    }

};
class UPIPayment : public Payment{
    public:
    void pay(double amount) override{
        cout<<"Paying "<< amount << " via UPI Transaction"<<endl;
    }
};
class CardPayment : public Payment{
    public:
    void pay(double amount) override{
        cout<<"Paying "<< amount << " via Card Transaction"<<endl;
    }
};
class WalletPayment : public Payment{
    public:
    void pay(double amount) override{
        cout<<"Paying "<< amount << " via Wallet Transaction"<<endl;
    }
};
int main() {
    Payment* p = new UPIPayment();
    PaymentProcess process(p);
    process.processPayment(1000);
    delete p;
    return 0;
}