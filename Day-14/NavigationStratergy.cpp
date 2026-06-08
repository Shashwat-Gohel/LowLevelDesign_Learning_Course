#include <iostream>
using namespace std;
class NavigationStrategy{
    public:
    virtual void calculateRoute() = 0;
    virtual ~NavigationStrategy() = default;
};
class CarRoute:public NavigationStrategy{
    public:
    void calculateRoute() override{
        cout<<"Calculating Route for Car..."<<endl;
    }
};
class BikeRoute:public NavigationStrategy{
    public:
    void calculateRoute() override{
        cout<<"Calculating Route for Bike..."<<endl;
    }
};
class WalkRoute:public NavigationStrategy{
    public:
    void calculateRoute() override{
        cout<<"Calculating Route for Foot..."<<endl;
    }
};
class NavigationService{
    private:
    NavigationStrategy* strategy;
    public:
    NavigationService(NavigationStrategy* strategy){
        this->strategy=strategy;
    }
    void calculateRoute(){
        strategy->calculateRoute();
    }
};
int main() {
    NavigationService service(new BikeRoute());
    service.calculateRoute();
    return 0;
}