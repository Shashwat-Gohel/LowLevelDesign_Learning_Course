/*
================================================================================
              CAB BOOKING SYSTEM (Day 26 LLD)
================================================================================
OOP & LLD Concepts Demonstrated:

1. Encapsulation:
   - All member variables are private, exposed only via getters/setters.

2. Inheritance & Polymorphism (Strategy Pattern for Fare):
   - FareStrategy is an abstract base class with a pure virtual calculateFare().
   - NormalFare, SurgeFare, NightFare each implement their own rate logic.
   - RideService only calls fareStrategy->calculateFare(distance).

3. Inheritance for Vehicle:
   - Vehicle is abstract. Bike, Sedan, SUV extend it.
   - Driver holds a Vehicle* and the type is decided at creation time.

4. Aggregation:
   - Driver holds a Vehicle* (vehicle exists independently of driver).

5. Association:
   - User and Ride know each other (neither owns the other).
   - Driver and Ride know each other.

6. SOLID Principles:
   - SRP: User, Driver, Vehicle, Ride, Payment each have one job.
   - OCP: Add SurgeFare without changing Ride or RideService.
   - LSP: NormalFare* or SurgeFare* can replace FareStrategy* safely.
   - ISP: FareStrategy only has calculateFare(). No mixed responsibilities.
   - DIP: RideService uses FareStrategy* and Payment*, not concrete types.

7. Concurrency Note:
   - Driver assignment must be inside a mutex lock to prevent two users
     from getting the same driver simultaneously.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

// ============================================================
//  ENUMS
// ============================================================

enum class RideStatus {
    REQUESTED,
    ACCEPTED,
    IN_PROGRESS,
    COMPLETED,
    CANCELLED
};

enum class VehicleType {
    BIKE,
    SEDAN,
    SUV
};

enum class PaymentStatus {
    PENDING,
    SUCCESS,
    FAILED
};

inline string rideStatusToString(RideStatus s) {
    switch (s) {
        case RideStatus::REQUESTED:   return "REQUESTED";
        case RideStatus::ACCEPTED:    return "ACCEPTED";
        case RideStatus::IN_PROGRESS: return "IN_PROGRESS";
        case RideStatus::COMPLETED:   return "COMPLETED";
        case RideStatus::CANCELLED:   return "CANCELLED";
    }
    return "UNKNOWN";
}

inline string vehicleTypeToString(VehicleType t) {
    switch (t) {
        case VehicleType::BIKE:  return "Bike";
        case VehicleType::SEDAN: return "Sedan";
        case VehicleType::SUV:   return "SUV";
    }
    return "Unknown";
}

inline string paymentStatusToString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::PENDING: return "PENDING";
        case PaymentStatus::SUCCESS: return "SUCCESS";
        case PaymentStatus::FAILED:  return "FAILED";
    }
    return "UNKNOWN";
}


// ============================================================
//  FARE STRATEGY (Strategy Pattern)
//  Responsibility: Define how fare is calculated.
//  OCP: Add new fare type without changing Ride or RideService.
// ============================================================
class FareStrategy {
public:
    virtual ~FareStrategy() = default;

    // Returns total fare for a given distance in km and vehicle type
    virtual double calculateFare(double distanceKm, VehicleType vehicleType) = 0;
};


// Base rates per km by vehicle type
inline double baseRatePerKm(VehicleType type) {
    switch (type) {
        case VehicleType::BIKE:  return 8.0;
        case VehicleType::SEDAN: return 14.0;
        case VehicleType::SUV:   return 20.0;
    }
    return 10.0;
}

// Normal Fare: base rate * distance
class NormalFare : public FareStrategy {
public:
    double calculateFare(double distanceKm, VehicleType vehicleType) override {
        double fare = baseRatePerKm(vehicleType) * distanceKm;
        cout << "[NormalFare] Base rate: Rs." << baseRatePerKm(vehicleType)
             << "/km | Distance: " << distanceKm << " km | Fare: Rs." << fare << "\n";
        return fare;
    }
};

// Surge Fare: 1.5x of normal fare (peak hours)
class SurgeFare : public FareStrategy {
public:
    double calculateFare(double distanceKm, VehicleType vehicleType) override {
        double base = baseRatePerKm(vehicleType) * distanceKm;
        double fare = base * 1.5;
        cout << "[SurgeFare] 1.5x surge applied | Base: Rs." << base
             << " | Surge Fare: Rs." << fare << "\n";
        return fare;
    }
};

// Night Fare: base + Rs.50 night charge
class NightFare : public FareStrategy {
public:
    double calculateFare(double distanceKm, VehicleType vehicleType) override {
        double base = baseRatePerKm(vehicleType) * distanceKm;
        double fare = base + 50.0;
        cout << "[NightFare] Night charge Rs.50 added | Base: Rs." << base
             << " | Night Fare: Rs." << fare << "\n";
        return fare;
    }
};


// ============================================================
//  VEHICLE (abstract base)
//  Inheritance: Bike, Sedan, SUV extend this.
// ============================================================
class Vehicle {
protected:
    string      vehicleId;
    string      vehicleNumber;   // e.g. "MH12AB1234"
    VehicleType vehicleType;

public:
    Vehicle(string id, string number, VehicleType type)
        : vehicleId(id), vehicleNumber(number), vehicleType(type) {}

    virtual ~Vehicle() = default;

    string      getVehicleId()     const { return vehicleId; }
    string      getVehicleNumber() const { return vehicleNumber; }
    VehicleType getVehicleType()   const { return vehicleType; }

    virtual void displayInfo() const {
        cout << "[Vehicle] " << vehicleTypeToString(vehicleType)
             << " | Number: " << vehicleNumber << "\n";
    }
};

class Bike : public Vehicle {
public:
    Bike(string id, string number) : Vehicle(id, number, VehicleType::BIKE) {}
    void displayInfo() const override {
        cout << "[Bike] Number: " << vehicleNumber << "\n";
    }
};

class Sedan : public Vehicle {
public:
    Sedan(string id, string number) : Vehicle(id, number, VehicleType::SEDAN) {}
    void displayInfo() const override {
        cout << "[Sedan] Number: " << vehicleNumber << "\n";
    }
};

class SUV : public Vehicle {
public:
    SUV(string id, string number) : Vehicle(id, number, VehicleType::SUV) {}
    void displayInfo() const override {
        cout << "[SUV] Number: " << vehicleNumber << "\n";
    }
};


// ============================================================
//  VEHICLE FACTORY (Factory Pattern)
//  Responsibility: Create Vehicle subclass by type string.
//  Caller never does new Sedan(...) directly.
// ============================================================
class VehicleFactory {
public:
    static Vehicle* createVehicle(const string& type, const string& id,
                                  const string& number) {
        if (type == "BIKE")  return new Bike(id, number);
        if (type == "SEDAN") return new Sedan(id, number);
        if (type == "SUV")   return new SUV(id, number);
        throw invalid_argument("Unknown vehicle type: " + type);
    }
};


// ============================================================
//  USER
//  Responsibility: Hold user identity info.
//  SRP: Does not contain booking logic.
// ============================================================
class User {
private:
    string userId;
    string name;
    string phone;
    string currentLocation;   // simplified as a string city/area

public:
    User(string id, string name, string phone, string location)
        : userId(id), name(name), phone(phone), currentLocation(location) {}

    string getUserId()         const { return userId; }
    string getName()           const { return name; }
    string getPhone()          const { return phone; }
    string getCurrentLocation() const { return currentLocation; }

    void displayInfo() const {
        cout << "[User] " << name << " | Phone: " << phone
             << " | Location: " << currentLocation << "\n";
    }
};


// ============================================================
//  DRIVER
//  Responsibility: Hold driver info and availability.
//  Aggregation: Driver holds Vehicle* (vehicle exists independently).
// ============================================================
class Driver {
private:
    string   driverId;
    string   name;
    double   rating;
    Vehicle* vehicle;     // not owned: vehicle can outlive driver record
    bool     isAvailable; // true = can accept rides

public:
    Driver(string id, string name, double rating, Vehicle* vehicle)
        : driverId(id), name(name), rating(rating),
          vehicle(vehicle), isAvailable(true) {}

    string   getDriverId()    const { return driverId; }
    string   getName()        const { return name; }
    double   getRating()      const { return rating; }
    Vehicle* getVehicle()     const { return vehicle; }
    bool     getIsAvailable() const { return isAvailable; }

    void setAvailable(bool available) { isAvailable = available; }

    void displayInfo() const {
        cout << "[Driver] " << name << " | Rating: " << rating
             << " | Available: " << (isAvailable ? "Yes" : "No")
             << " | Vehicle: " << vehicleTypeToString(vehicle->getVehicleType())
             << " (" << vehicle->getVehicleNumber() << ")\n";
    }
};


// ============================================================
//  PAYMENT (Abstract Base — Strategy Pattern)
//  Responsibility: Define interface for all payment methods.
//  DIP: RideService uses Payment*, not the concrete type.
// ============================================================
class Payment {
protected:
    string        paymentId;
    double        amount;
    PaymentStatus paymentStatus;

public:
    Payment(string id, double amount)
        : paymentId(id), amount(amount), paymentStatus(PaymentStatus::PENDING) {}

    virtual ~Payment() = default;

    virtual bool processPayment() = 0;

    string        getPaymentId()     const { return paymentId; }
    double        getAmount()        const { return amount; }
    PaymentStatus getPaymentStatus() const { return paymentStatus; }

    void displayStatus() const {
        cout << "[Payment] ID: " << paymentId
             << " | Amount: Rs." << amount
             << " | Status: " << paymentStatusToString(paymentStatus) << "\n";
    }
};

class CardPayment : public Payment {
private:
    string cardNumber;
public:
    CardPayment(string id, double amount, string cardNumber)
        : Payment(id, amount), cardNumber(cardNumber) {}

    bool processPayment() override {
        cout << "[CardPayment] Charging card ending in "
             << cardNumber.substr(cardNumber.size() - 4)
             << " | Amount: Rs." << amount << "\n";
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[CardPayment] Payment successful.\n";
        return true;
    }
};

class UPIPayment : public Payment {
private:
    string upiId;
public:
    UPIPayment(string id, double amount, string upiId)
        : Payment(id, amount), upiId(upiId) {}

    bool processPayment() override {
        cout << "[UPIPayment] Sending Rs." << amount
             << " to UPI: " << upiId << "\n";
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[UPIPayment] Payment successful.\n";
        return true;
    }
};


// ============================================================
//  RIDE
//  Responsibility: Track trip details and status.
//  Association: Knows User, Driver, FareStrategy — does not own them.
// ============================================================
class Ride {
private:
    string        rideId;
    User*         user;           // who requested
    Driver*       driver;         // who accepted (nullptr until accepted)
    string        source;
    string        destination;
    double        distanceKm;
    double        fare;
    RideStatus    rideStatus;
    FareStrategy* fareStrategy;   // injected: does not own

public:
    Ride(string id, User* user, string source, string destination,
         double distanceKm, FareStrategy* fareStrategy)
        : rideId(id), user(user), driver(nullptr), source(source),
          destination(destination), distanceKm(distanceKm), fare(0.0),
          rideStatus(RideStatus::REQUESTED), fareStrategy(fareStrategy) {}

    string     getRideId()     const { return rideId; }
    User*      getUser()       const { return user; }
    Driver*    getDriver()     const { return driver; }
    RideStatus getRideStatus() const { return rideStatus; }
    double     getFare()       const { return fare; }

    void assignDriver(Driver* d) {
        driver = d;
        rideStatus = RideStatus::ACCEPTED;
        d->setAvailable(false);
        cout << "[Ride] Driver " << d->getName()
             << " assigned to ride " << rideId << "\n";
    }

    void startRide() {
        if (rideStatus != RideStatus::ACCEPTED) {
            cout << "[Ride] Cannot start. Ride is not in ACCEPTED state.\n";
            return;
        }
        rideStatus = RideStatus::IN_PROGRESS;
        cout << "[Ride] " << rideId << " started. "
             << source << " -> " << destination << "\n";
    }

    // Calculate fare when the ride ends
    void completeRide() {
        if (rideStatus != RideStatus::IN_PROGRESS) {
            cout << "[Ride] Cannot complete. Ride is not IN_PROGRESS.\n";
            return;
        }
        fare = fareStrategy->calculateFare(distanceKm, driver->getVehicle()->getVehicleType());
        rideStatus = RideStatus::COMPLETED;
        driver->setAvailable(true);   // driver is free again
        cout << "[Ride] " << rideId << " COMPLETED. Total fare: Rs." << fare << "\n";
    }

    void cancelRide() {
        if (rideStatus == RideStatus::COMPLETED ||
            rideStatus == RideStatus::CANCELLED) {
            cout << "[Ride] Cannot cancel. Current status: "
                 << rideStatusToString(rideStatus) << "\n";
            return;
        }
        if (driver != nullptr) {
            driver->setAvailable(true);   // release driver
        }
        rideStatus = RideStatus::CANCELLED;
        cout << "[Ride] " << rideId << " CANCELLED.\n";
    }

    void displayInfo() const {
        cout << "[Ride] ID: " << rideId
             << " | User: " << user->getName()
             << " | Driver: " << (driver ? driver->getName() : "Not assigned")
             << " | " << source << " -> " << destination
             << " | Fare: Rs." << fare
             << " | Status: " << rideStatusToString(rideStatus) << "\n";
    }
};


// ============================================================
//  RIDE SERVICE
//  Responsibility: Orchestrate the full ride flow.
//  SRP: Only ride-matching and ride management logic lives here.
//  DIP: Uses FareStrategy* and Payment* abstractions.
// ============================================================
class RideService {
private:
    vector<Driver*> availableDrivers;
    vector<Ride*>   allRides;
    int             rideCounter;

public:
    RideService() : rideCounter(1) {}

    void registerDriver(Driver* driver) {
        availableDrivers.push_back(driver);
        cout << "[RideService] Driver registered: " << driver->getName() << "\n";
    }

    // Find an available driver whose vehicle type matches the request
    // In a real system, this check + assignment is inside a mutex lock
    Driver* findDriver(VehicleType requestedType) {
        for (Driver* driver : availableDrivers) {
            if (driver->getIsAvailable() &&
                driver->getVehicle()->getVehicleType() == requestedType) {
                return driver;
            }
        }
        return nullptr;
    }

    // Create and start the booking flow
    Ride* requestRide(User* user, const string& source,
                      const string& destination, double distanceKm,
                      VehicleType vehicleType, FareStrategy* fareStrategy) {
        cout << "\n--- Ride request by " << user->getName()
             << " from " << source << " to " << destination << " ---\n";

        // Step 1: Find a driver
        Driver* driver = findDriver(vehicleType);
        if (driver == nullptr) {
            cout << "[RideService] No " << vehicleTypeToString(vehicleType)
                 << " available right now.\n";
            return nullptr;
        }

        // Step 2: Create the ride
        string rideId = "RIDE" + to_string(rideCounter++);
        Ride* ride = new Ride(rideId, user, source, destination,
                              distanceKm, fareStrategy);
        allRides.push_back(ride);

        // Step 3: Assign driver (status → ACCEPTED)
        ride->assignDriver(driver);

        return ride;
    }

    // Complete ride and process payment
    bool completeRide(Ride* ride, Payment* payment) {
        cout << "\n--- Completing ride " << ride->getRideId() << " ---\n";

        // Step 4: Start ride (status → IN_PROGRESS)
        ride->startRide();

        // Step 5: Complete ride, calculate fare (status → COMPLETED)
        ride->completeRide();

        // Step 6: Process payment
        cout << "[RideService] Initiating payment of Rs."
             << ride->getFare() << "\n";
        bool ok = payment->processPayment();
        payment->displayStatus();

        if (ok) {
            cout << "[RideService] Ride complete. Receipt generated.\n";
            ride->displayInfo();
        } else {
            cout << "[RideService] Payment failed. Please retry.\n";
        }
        return ok;
    }

    ~RideService() {
        for (Ride* ride : allRides) delete ride;
    }
};


// ============================================================
//  DRIVER CODE (main)
//  Demonstrates: ride request, driver matching, fare calc, payment.
// ============================================================
int main() {

    // --- Setup vehicles ---
    Vehicle* bike1  = VehicleFactory::createVehicle("BIKE",  "V001", "MH12BK1111");
    Vehicle* sedan1 = VehicleFactory::createVehicle("SEDAN", "V002", "MH12SD2222");
    Vehicle* suv1   = VehicleFactory::createVehicle("SUV",   "V003", "MH12SV3333");

    // --- Setup drivers ---
    Driver driver1("D001", "Ramesh", 4.8, bike1);
    Driver driver2("D002", "Suresh", 4.5, sedan1);
    Driver driver3("D003", "Mahesh", 4.9, suv1);

    driver1.displayInfo();
    driver2.displayInfo();
    driver3.displayInfo();

    // --- Setup users ---
    User user1("U001", "Shashwat", "9876543210", "Andheri");
    User user2("U002", "Priya",    "9998887776", "Bandra");

    user1.displayInfo();
    user2.displayInfo();

    // --- Setup fare strategies ---
    NormalFare normalFare;
    SurgeFare  surgeFare;
    NightFare  nightFare;

    // --- Setup ride service ---
    RideService rideService;
    rideService.registerDriver(&driver1);
    rideService.registerDriver(&driver2);
    rideService.registerDriver(&driver3);

    // === Scenario 1: Shashwat books a Sedan with normal fare + UPI payment ===
    Ride* ride1 = rideService.requestRide(
        &user1, "Andheri", "Bandra", 5.0,
        VehicleType::SEDAN, &normalFare);

    if (ride1 != nullptr) {
        // UPI payment for the ride fare (fare is set after completeRide)
        UPIPayment upiPay("PAY001", 70.0, "shashwat@upi");
        // Note: in a real system, amount would come from ride->getFare() after completion
        rideService.completeRide(ride1, &upiPay);
    }

    // === Scenario 2: Priya books an SUV with surge pricing ===
    cout << "\n";
    Ride* ride2 = rideService.requestRide(
        &user2, "Bandra", "Juhu", 8.0,
        VehicleType::SUV, &surgeFare);

    if (ride2 != nullptr) {
        CardPayment cardPay("PAY002", 240.0, "4111111111111111");
        rideService.completeRide(ride2, &cardPay);
    }

    // === Scenario 3: Request a Bike — show night fare ===
    cout << "\n";
    Ride* ride3 = rideService.requestRide(
        &user1, "Andheri", "Goregaon", 6.0,
        VehicleType::BIKE, &nightFare);

    if (ride3 != nullptr) {
        UPIPayment upiPay2("PAY003", 98.0, "shashwat@upi");
        rideService.completeRide(ride3, &upiPay2);
    }

    // === Scenario 4: Try Sedan again — driver2 is now free after completing ride ===
    cout << "\n--- Checking driver availability after all rides ---\n";
    driver2.displayInfo();   // should be available again

    // Clean up heap vehicles
    delete bike1;
    delete sedan1;
    delete suv1;

    return 0;
}
