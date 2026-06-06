#include <iostream>
using namespace std;
class Payment{
    public:
    virtual void pay(double amount) = 0;
    virtual ~Payment() = default; 
};
class BookingService{
    private: 
    Payment*  payment;
    public:
    BookingService(Payment* p){
        this->payment = p;
    }
    void bookTicket(double amount){
        payment->pay(amount);
        cout << "Ticket Booked Successfully" << endl;
    }
};
class UPIPayment:public Payment{
    public:
    void pay(double amount) override{
        cout<<"Amount of "<<amount<<" paid via UPI Payment"<<endl;
    }
};
class CardPayment:public Payment{
    public:
    void pay(double amount) override{
        cout<<"Amount of "<<amount<<" paid via Card Payment"<<endl;
    }
};
class WalletPayment:public Payment{
    public:
    void pay(double amount) override{
        cout<<"Amount of "<<amount<<" paid via Wallet Payment"<<endl;
    }
};
int main() {
    Payment* p = new UPIPayment();
    BookingService book(p);
    book.bookTicket(200);
    return 0;
}