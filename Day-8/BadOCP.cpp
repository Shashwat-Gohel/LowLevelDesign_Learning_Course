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
//This is an bad design for Open CLose Principle because for every new payment type we need 
// to modify teh existing code, and due to this bugs may be introduced
// Solution to OCP is to use "ABSTRACTION".