#include <iostream>
using namespace std;
//Target
class PaymentGateway{
    public:
    virtual void pay() = 0;
    virtual ~PaymentGateway() = default;
};
//Adaptee
class Razorpay{
    public:
    void makepayment(){
        cout<<"Razorpay Payment"<<endl;
    }
};
//Adapter
class RazorpayAdapter:public PaymentGateway{
    private:
    Razorpay razorpay;
    public:
    void pay() override{
        razorpay.makepayment();
    }
};
int main() {
    PaymentGateway* gateway=new RazorpayAdapter();
    gateway->pay();
    return 0;
}