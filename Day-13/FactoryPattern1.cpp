#include <iostream>
using namespace std;
class Payment{
public:
    int amount;
    virtual void pay(int amount) = 0;
    virtual ~Payment() = default;
};

class UPIPayment : public Payment{
    public:
    void pay(int amount) override{
        cout<<"Paying amount "<<amount<<" via UPI"<<endl;
    }
};
class CardPayment : public Payment{
    public:
    void pay(int amount) override{
        cout<<"Paying amount "<<amount<<" via Card"<<endl;
    }
};
class WalletPayment : public Payment{
    public:
    void pay(int amount) override{
        cout<<"Paying amount "<<amount<<" via Wallet"<<endl;
    }
};
class PaymentFactory{
    public:
    static Payment* createPayment(string type){
        if(type == "UPI"){
            return new UPIPayment();
        }
        else if(type == "Card"){
            return new CardPayment();
        }
        else if(type == "Wallet"){
            return new WalletPayment();
        }
        return nullptr;
    }
};
int main() {
    Payment* payment = PaymentFactory::createPayment("UPI");
    payment->pay(3000);
    return 0;
}