// class NotificationService
// {
// public:

//     void sendNotification(string type)
//     {
//         if(type == "SMS")
//         {
//             cout<<"SMS";
//         }
//         else if(type == "EMAIL")
//         {
//             cout<<"EMAIL";
//         }
//     }
// };
// Refactor the OCP code 
#include <iostream>
using namespace std;
class NotificationService{
    public:
    virtual void send() = 0;
};
class SMSNotification : public NotificationService{
    public:
        void send() override{
            cout<<"Sending SMS Notification"<<endl;
        }
};
class EmailNotification : public NotificationService{
    public:
        void send() override{
            cout<<"Sending Email Notification"<<endl;
        }
};

int main() {
    NotificationService* notification;

    notification = new SMSNotification();
    notification->send();

    notification = new EmailNotification();
    notification->send();
    return 0;
}