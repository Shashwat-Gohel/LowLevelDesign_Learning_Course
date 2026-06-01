#include <iostream>
using namespace std;
class Payment{
    public:
        virtual void processpayment(){
            cout<<"Payment Process Happening";
        }
};
class UPIPayment : public Payment{
    public: 
        void processpayment() override{
            cout<<"Processing and UPI Payment"<<endl;
        }
};
class CardPayment : public Payment{
    public: 
        void processpayment() override{
            cout<<"Processing and Card Payment"<<endl;
        }
};
class WalletPayment : public Payment{
    public: 
        void processpayment() override{
            cout<<"Processing and Wallet Payment"<<endl;
        }
};
int main() {
    Payment* Payment;
    Payment = new UPIPayment();
    Payment->processpayment();
    Payment = new CardPayment();
    Payment->processpayment();
    Payment = new WalletPayment();
    Payment->processpayment();
    return 0;
}