// class OrderService{
// private:
//     EmailNotification email;
// public:
//     void placeOrder(){
//         email.send();
//     }
// };
//Refactor the code so that there is no DIP violation
#include <iostream>
using namespace std;
class Notification{
    public:
    virtual void send()=0;
    virtual ~Notification() = default;
};
class EmailService: public Notification{
    public:
    void send() override{
        cout<<"Sending an Email as a Notification"<<endl;
    }
};
class OrderService{
    private:
    Notification* notification;
    public:
    OrderService(Notification* n){
        notification = n;
    }
    void placeOrder(){
        cout<<"Order Placed Successfully"<<endl;
        notification->send();
    }
    
};
int main() {
    EmailService email;
    OrderService order(&email);
    order.placeOrder();
    return 0;
}