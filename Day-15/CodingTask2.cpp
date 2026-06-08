#include <iostream>
#include <vector>
using namespace std;

// Observer Interface
class OrderObserver {
public:
    virtual void update(string status) = 0;
    virtual ~OrderObserver() = default;
};

// Concrete Observer - Customer
class Customer : public OrderObserver {
private:
    string name;

public:
    Customer(string name) : name(name) {}

    void update(string status) override {
        cout << "[Customer] " << name
             << " received update: "
             << status << endl;
    }
};

// Concrete Observer - Restaurant
class Restaurant : public OrderObserver {
private:
    string name;

public:
    Restaurant(string name) : name(name) {}

    void update(string status) override {
        cout << "[Restaurant] " << name
             << " received update: "
             << status << endl;
    }
};

// Concrete Observer - Delivery Partner
class DeliveryPartner : public OrderObserver {
private:
    string name;

public:
    DeliveryPartner(string name) : name(name) {}

    void update(string status) override {
        cout << "[Delivery Partner] " << name
             << " received update: "
             << status << endl;
    }
};

// Subject
class Order {
private:
    vector<OrderObserver*> observers;
    string currentStatus;

public:
    void addObserver(OrderObserver* observer) {
        observers.push_back(observer);
    }

    void notifyAll() {
        for (auto observer : observers) {
            observer->update(currentStatus);
        }
    }

    void updateStatus(string status) {
        currentStatus = status;

        cout << "\nOrder Status Changed To: "
             << currentStatus << endl;

        notifyAll();
    }
};

int main() {

    Order order;

    Customer customer("Shashwat");
    Restaurant restaurant("Mehfil");
    DeliveryPartner partner("Rahul");

    order.addObserver(&customer);
    order.addObserver(&restaurant);
    order.addObserver(&partner);

    order.updateStatus("Order Placed");
    order.updateStatus("Preparing");
    order.updateStatus("Out For Delivery");
    order.updateStatus("Delivered");
    return 0;
}