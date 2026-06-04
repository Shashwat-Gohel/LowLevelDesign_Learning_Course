#include <iostream>
using namespace std;
class Device{
    public:
    virtual void start() = 0;
};
class WifiEnabledDevice : public Device{
    public:
    virtual void connect() = 0;
};
class SmartTV : public WifiEnabledDevice{
    public:
    void start() override{
        cout<<"Turning the TV on..."<<endl;
    }
    void connect() override{
        cout<<"Connecting the TV with Wifi..."<<endl;
    }
};
class SmartSpeaker : public WifiEnabledDevice{
    public:
    void start() override{
        cout<<"Turning the Speaker on..."<<endl;
    }
    void connect() override{
        cout<<"Connecting the Speaker with Wifi..."<<endl;
    }
};
class ElectricBuld : public Device{
    public:
    void start() override{
        cout<<"Turning the Bulb On..."<<endl;
    }
};
void smart(WifiEnabledDevice* d){
    d->start();
    d->connect();
};
void notsmart(Device* dev){
    dev->start();
}
int main() {
    WifiEnabledDevice* d1(new SmartTV());
    smart(d1);
    WifiEnabledDevice* d2(new SmartSpeaker());
    smart(d2);
    Device* d3(new ElectricBuld());
    notsmart(d3);
    return 0;
}