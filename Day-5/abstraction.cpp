#include <iostream>
using namespace std;
class payment{
    public:
    virtual void processPayment() = 0;
};
class UpiPayment : public payment{
    public:
    void processPayment() override{
        cout<<"UPI Payment";
    }
};
class cardPayment : public payment{
    public:
    void processPayment() override{
        cout<<"Card Payment";
    }
};
int main() {
    return 0;
}