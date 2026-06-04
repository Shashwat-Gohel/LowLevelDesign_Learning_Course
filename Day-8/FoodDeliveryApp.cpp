#include <iostream>
#include <vector>
using namespace std;
class SwigyPayment{
    public:
        virtual void processpayment() = 0;
        virtual ~SwigyPayment() = default;
};
class UPIPayment : public SwigyPayment{
    public:
        void processpayment() override{
            cout<<"Paying via UPI"<<endl;
        }
};
class CardPayment : public SwigyPayment{
    public:
        void processpayment() override{
            cout<<"Paying via Card"<<endl;
        }
};
class WalletPayment : public SwigyPayment{
    public:
        void processpayment() override{
            cout<<"Paying via Wallet"<<endl;
        }
};
class NetBankingPayment : public SwigyPayment{
    public:
        void processpayment() override{
            cout<<"Paying via NetBanking"<<endl;
        }
};
int main() {
    vector<SwigyPayment*> payments;
    payments.push_back(new UPIPayment());
    payments.push_back(new CardPayment());
    payments.push_back(new WalletPayment());
    payments.push_back(new NetBankingPayment());
    for(auto payment : payments){
        payment->processpayment();
    }
    return 0;
}
// SwigyPayment represents a contract for all payment methods. 
// Making it abstract ensures that every payment type provides its own implementation 
// while allowing the system to work with a common interface.