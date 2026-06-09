#include <iostream>
using namespace std;
// Target
class Navigation{
    public:
    virtual void navigate()=0;
    virtual ~Navigation() = default;
};
//Adaptee
class GoogleMaps{
    public:
    void findRoute(){
        cout<<"Google Maps Finding Route For You..."<<endl;
    }
};
//Adapter
class GoogleMapAdapter:public Navigation{
    private:
    GoogleMaps gp;
    public:
    void navigate() override{
        gp.findRoute();
    }
};
int main() {
    Navigation* nav = new GoogleMapAdapter();
    nav->navigate();
    return 0;
}