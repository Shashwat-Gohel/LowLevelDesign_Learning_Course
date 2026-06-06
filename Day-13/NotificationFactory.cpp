#include <iostream>
using namespace std;
class Notification{
    public:
    virtual void send()=0;
    virtual ~Notification() = default;
};
class EmailService:public Notification{
    public:
    void send() override{
        cout<<"Sending the Notification over Email."<<endl;
    }
};
class SMSService:public Notification{
    public:
    void send() override{
        cout<<"Sending the Notification over SMS."<<endl;
    }
};
class WhatsappService:public Notification{
    public:
    void send() override{
        cout<<"Sending the Notification over WhatsApp."<<endl;
    }
};
class NotificationFactory{
    public:
    static Notification* sendNotification(string type){
        if(type == "Email"){
            return new EmailService();
        }
        if(type == "SMS"){
            return new SMSService();
        }
        if(type == "Whatsapp"){
            return new WhatsappService();
        }
        return nullptr;
    }
};
int main() {
    Notification* notification = NotificationFactory::sendNotification("SMS");
    notification->send();
    return 0;
}