#include <iostream>
using namespace std;
class Payment{
    public:
        virtual void paymentprocess() = 0;
};
class UPIPayment : public Payment{
    public:
        void paymentprocess() override{
            cout<<"UPI Payment"<<endl;
        }
};
class Cardpayment : public Payment{
    public:
        void paymentprocess() override{
            cout<<"Card Payment"<<endl;
        }
};
class Walletpayment : public Payment{
    public: 
        void paymentprocess() override{
            cout<<"Wallet Payment"<<endl;
        }
};
int main() {
    return 0;
}

// So now if payPal payment option comes then we do not modify 
// the payment class, we add a new class with the payment type as PayPal;