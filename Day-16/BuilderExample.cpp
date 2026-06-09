#include <iostream>
using namespace std;
class Pizza{
    public:
    string size;
    bool cheese;
    bool paneer;
    bool mushroom;
};
class PizzaBuilder{
    private:
    Pizza p1;
    public:
    PizzaBuilder& setSize(string size){
        p1.size=size;
        return* this;
    }
    PizzaBuilder& isCheese(){
        p1.cheese=true;
        return* this;
    }
    PizzaBuilder& isPaneer(){
        p1.paneer=true;
        return* this;
    }
    PizzaBuilder& isMushroom(){
        p1.mushroom=true;
        return* this;
    }
    Pizza build(){
        return p1;
    }
};
int main() {
    Pizza p1= PizzaBuilder().setSize("Large").isCheese().isPaneer().isMushroom().build();
    return 0;
}   