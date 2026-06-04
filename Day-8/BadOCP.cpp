#include<iostream>
#include<string>
using namespace std;
class PaymentService
{
public:
    void processPayment(string type)
    {
        if(type == "UPI")
        {
            cout<<"UPI Payment";
        }
        else if(type == "CARD")
        {
            cout<<"Card Payment";
        }
        else if(type == "WALLET")
        {
            cout<<"Wallet Payment";
        }
    }
};