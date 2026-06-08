// MOST COMMONLY ASKED INTERVIEW LEVEL QUESTION FOR STRATERGY PATTERN
#include <iostream>
using namespace std;
class DiscountStrategy{
public:
    virtual int applyDiscount(int amount) = 0;
    virtual ~DiscountStrategy() = default;
};

class NoDiscount : public DiscountStrategy{
public:
    int applyDiscount(int amount) override{
        return amount;
    }
};

class FestivalDiscount : public DiscountStrategy{
public:
    int applyDiscount(int amount) override{
        return amount - (amount * 5 / 100);
    }
};

class PremiumUserDiscount : public DiscountStrategy{
public:
    int applyDiscount(int amount) override{
        return amount - (amount * 10 / 100);
    }
};

class DiscountService{
private:
    DiscountStrategy* strategy;
public:
    DiscountService(DiscountStrategy* strategy){
        this->strategy = strategy;
    }
    void applyDiscount(int amount){
        cout << "Final Amount = "<< strategy->applyDiscount(amount)<< endl;
    }
};

int main(){
    DiscountService service(new PremiumUserDiscount());
    service.applyDiscount(1000);
    return 0;
}