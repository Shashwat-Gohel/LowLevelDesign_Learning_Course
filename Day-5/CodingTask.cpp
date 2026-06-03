#include <iostream>
using namespace std;
class Notification{
    public: 
        virtual void send() = 0;
};
class SMSNotification : public Notification{
    public:
        void send() override{
            cout<<"Sending SMS Notification"<<endl;
        } 
};
class EmailNotification : public Notification{
    public:
        void send() override{
            cout<<"Sending Email Notification"<<endl;
        } 
};
class PushNotification : public Notification{
    public:
        void send() override{
            cout<<"Sending Push Notification"<<endl;
        } 
};
int main() {
    Notification* notification;

    notification = new SMSNotification();
    notification->send();

    notification = new EmailNotification();
    notification->send();

    notification = new PushNotification();
    notification->send();
    return 0;
}