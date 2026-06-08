#include <iostream>
using namespace std;
class DeliveryStratergy{
    public:
    virtual void deliver() = 0;
    virtual ~DeliveryStratergy() = default;
};
class NormalDelivery:public DeliveryStratergy{
    public:
    void deliver() override{
        cout<<"Order has an Normal Delivery Service"<<endl;
    }
};
class ExpressDelivery:public DeliveryStratergy{
    public:
    void deliver() override{
        cout<<"Order has an Express Delivery Service"<<endl;
    }
};
class PremiumDelivery:public DeliveryStratergy{
    public:
    void deliver() override{
        cout<<"Order has an Premium Delivery Service"<<endl;
    }
};
class DeliveryService{
    private:
    DeliveryStratergy* stratergy;
    public:
    DeliveryService(DeliveryStratergy* stratergy){
        this->stratergy=stratergy;
    }
    void deliver(){
        stratergy->deliver();
    }
};
int main() {
    DeliveryService service(new ExpressDelivery());
    service.deliver();
    return 0;
}