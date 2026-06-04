// class DiscountCalculator{
// public:
//     int calculateDiscount(string customerType){
//         if(customerType == "REGULAR")
//             return 5;
//         if(customerType == "PREMIUM")
//             return 10;
//         return 0;
//     }
// };
// Refactor this so that the OCP is not violated

#include <iostream>
using namespace std;
class Discount{
    public:
        virtual int calculateDiscount() = 0;
};
class RegularDiscount : public Discount{
    public:
        int calculateDiscount() override{
            return 5;
        }
};
class PremiumDiscount : public Discount{
    public:
    int calculateDiscount() override{
        return 10;
    }
};
int main() {
    Discount* d1 = new  RegularDiscount;
    cout<<d1->calculateDiscount()<<"%"<<endl;
    Discount* d2 = new  PremiumDiscount;
    cout<<d2->calculateDiscount()<<"%"<<endl;
    return 0;
}