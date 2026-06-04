#include <iostream>
using namespace std;
//Payment class has very high cohesion as all the methods are related to each other. 
class Payment{
    public:
    void processPayment();
    void refundPayment();
    void confirmPayment();
};
//Employee Class has low cohesion as the methods are not that much connected with each other.
class Employee{
    public:
    void saveUser();
    void processPayment();
    void sendEmail();
};
