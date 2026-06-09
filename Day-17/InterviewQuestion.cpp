#include <iostream>
using namespace std;
//Target
class PaymentGateway{
    public:
    virtual void pay()=0;
    virtual ~PaymentGateway()=default;
};
//Adaptee
class Razorpay{
    public:
    void makepayment(){
        cout<<"RazorPay Payment in Progress..."<<endl;
    }
};
class Stripe{
    public:
    void processTransaction(){
        cout<<"Stripe Payment in Progress..."<<endl;
    }
};
class Paypal{
    public:
    void executePayment(){
        cout<<"PayPal Payment in Progress..."<<endl;
    }
};
//Adapter
class RazorpayAdapter:public PaymentGateway{
    private:
    Razorpay r;
    public:
    void pay() override{
        r.makepayment();
    }
};
class StripeAdapter:public PaymentGateway{
    private:
    Stripe s;
    public:
    void pay() override{
        s.processTransaction();
    }
};
class PaypalAdapter:public PaymentGateway{
    private:
    Paypal p;
    public:
    void pay() override{
        p.executePayment();
    }
};
int main() {
    PaymentGateway* p1 = new RazorpayAdapter();
    p1->pay();
    PaymentGateway* p2 = new StripeAdapter();
    p2->pay();
    PaymentGateway* p3 = new PaypalAdapter();
    p3->pay();
    return 0;
}