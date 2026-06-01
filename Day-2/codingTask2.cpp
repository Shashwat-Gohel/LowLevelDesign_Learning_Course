#include <iostream>
using namespace std;
class Product{
    private:
        int price;
    public:
        string name;
    Product(){
        name = "Unknown";
        price = 0;
    }
    void setPrice(int p){
        if(p>0){
            price = p;
        }
    }
    int getPrice(){
        return price;
    }
};
int main() {
    Product p1;
    p1.name = "Laptop";
    p1.setPrice(4000);
    cout<<"Price of the Product is : "<<p1.getPrice()<<endl;
    return 0;
}