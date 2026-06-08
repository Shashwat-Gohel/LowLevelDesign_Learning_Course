#include <iostream>
#include <vector>
using namespace std;
class Investers{
    public:
    virtual void update() = 0;
};
class MobileUsers:public Investers{
    private:
    string name;
    int phNo;
    public:
    MobileUsers(string name,int ph){
        this->name=name;
        this->phNo=ph;
    }
    void update() override{
        cout<<" Notification Sent to : "<<endl;
        cout<<"Name : "<<name<<endl;
        cout<<"PhoneNumber : "<<phNo<<endl;
    }
};
class EmailUsers:public Investers{
    private:
    string name;
    string Email;
    public:
    EmailUsers(string name,string email){
        this->name=name;
        this->Email=email;
    }
    void update() override{
        cout<<" Notification Sent to : "<<endl;
        cout<<"Name : "<<name<<endl;
        cout<<"Email : "<<Email<<endl;
    }
};
class Stock{
    private:
    vector<Investers*> investors;
    public:
    void investor(Investers* inv){
        investors.push_back(inv);
    }
    void notifyAll(){
        for(auto inv : investors){
            inv->update();
        }
    }
    void updatePrice(){
        cout<<"Prices have being Updated"<<endl;
        notifyAll();
    }
};
int main() {
    Stock s1;
    MobileUsers m1("shashwat", 94033);
    EmailUsers e1("Nihar", "nihar.k1@ahduni.edu.in");
    s1.investor(&m1);
    s1.investor(&e1);
    s1.updatePrice();
    return 0;
}