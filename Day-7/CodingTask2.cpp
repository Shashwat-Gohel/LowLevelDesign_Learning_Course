// class Order{
// public:
//     void processPayment();
//     void generateInvoice();
//     void sendEmail();
// };
// Refactor this above code so that SRP is not violated.

#include <iostream>
using namespace std;
class Order{
    private:
        string username;
        string name;
        int price;
        int discount;
        string manufacturer;
    public:
    Order(string u,string n, int p, int d, string m){
        username = u;
        name = n;
        price = p;
        discount = d;
        manufacturer = m;
    }
    string getUserName(){
        return username;
    }
    string getName(){
        return name;
    }
    int getPrice(){
        return price;
    }
    int getFinalprice(){
        return price-discount;
    }
    int getDiscount(){
        return discount;
    }
    string getmanufacturer(){
        return manufacturer;
    }
};
class Payment{
    public:
    int processPayment(Order& ord)
    {
        return ord.getPrice() - ord.getDiscount();
    }
};
class generateInvoice{
    public:
    void generateReceipt(Order& ord){
        cout<<"Generating Receipt : "<<endl;
        cout<<"Details : "<<endl
            <<"Name : "<<ord.getName()<<endl
            <<" "
            <<" Price : "<<ord.getPrice()<<endl
            <<" "
            <<"Discount : "<<ord.getDiscount()<<endl
            <<" "
            <<"Final Price : "<<ord.getFinalprice()<<endl;
    }
};
class NotificationService{
    public:
        void EmailService(Order& ord){
            cout<<"Sending Email Notification to user :"<<endl
                << " "
                <<"Name : "<<ord.getUserName()<<endl
                <<" "
                <<"Order : "<<ord.getName()<<endl
                << " "
                <<"Final Price : "<<ord.getFinalprice()<<endl;
        }
};
int main() {
    Order ord("Shashwat", "Laptop", 50000, 4000, "Dell Industries");
    Payment pay;
    pay.processPayment(ord);
    generateInvoice inv;
    inv.generateReceipt(ord);
    NotificationService email;
    email.EmailService(ord);
    return 0;
}