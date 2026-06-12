/*
================================================================================
                    PARKING LOT SYSTEM (Day 21 LLD)
================================================================================
OOP & LLD Core Concepts Implemented:
1. Inheritance & Polymorphism:
   - Base class 'Vehicle' has a virtual destructor, allowing future subclasses 
     (e.g., Car, Bike, Truck) to safely extend it.
2. Encapsulation:
   - Member variables are private/protected and only accessible via getters/setters.
3. Composition & Aggregation:
   - Composition: ParkingFloor has/owns ParkingSpots (lifetime managed internally).
   - Aggregation: ParkingLot aggregates ParkingFloors.
4. SRP (Single Responsibility Principle):
   - Vehicle: Holds state and details of the vehicle.
   - ParkingSpot: Manages occupancy and validation of a single spot.
   - ParkingFloor: Manages a collection of spots on a specific floor.
   - ParkingLot: Orchestrates floors, entry/exit, and general parking logic.

--------------------------------------------------------------------------------
LLD Interview Cheat-Sheet & Extension Points (Must Know!):
1. Concurrency / Thread-Safety:
   - In a real system, multiple entry/exit gates park/remove vehicles concurrently.
   - Solution: Use mutexes (e.g., std::mutex) to synchronize access to findAvailableSpot() 
     and reservation state in ParkingFloor/ParkingLot.
2. Spot Assignment Strategy (Strategy Pattern):
   - Instead of hardcoding first-available spot search, define a 'SpotAssignmentStrategy' 
     interface (e.g., NearestToEntrance, LowestFloorFirst, Random).
3. Payment & Pricing System (Strategy Pattern):
   - Separate pricing logic (e.g., hourly rate, flat rate, vehicle-specific rate) 
     using a 'PricingStrategy' interface to keep billing decoupled.
4. Singleton Pattern:
   - Often, ParkingLot is modeled as a Singleton since there's typically only one physical lot.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Enum representing the type of vehicle.
enum class VehicleType {
    BIKE,
    CAR,
    TRUCK
};

// Helper function to convert VehicleType to string for display purposes.
inline string vehicleTypeToString(VehicleType type) {
    switch (type) {
        case VehicleType::BIKE:  return "Bike";
        case VehicleType::CAR:   return "Car";
        case VehicleType::TRUCK: return "Truck";
    }
    return "Unknown";
}

/*
================================================================================
                                VEHICLE
================================================================================
*/
class Vehicle {
protected:
    string vehicleNumber;
    VehicleType type;

public:
    Vehicle(string number, VehicleType type)
        : vehicleNumber(number), type(type) {}

    // Virtual destructor is critical to ensure proper cleanup of derived class structures.
    virtual ~Vehicle() = default;

    VehicleType getType() const { return type; }
    string getNumber() const { return vehicleNumber; }
};

/*
================================================================================
                              PARKING SPOT
================================================================================
*/
class ParkingSpot {
private:
    string spotId;
    VehicleType spotType;
    Vehicle* parkedVehicle; // nullptr implies the spot is vacant

public:
    ParkingSpot(string id, VehicleType type)
        : spotId(id), spotType(type), parkedVehicle(nullptr) {}

    // Check if the spot is unoccupied.
    bool isAvailable() const {
        return parkedVehicle == nullptr;
    }

    // Double-check compatibility: spot must be available and vehicle type must match.
    bool canPark(const Vehicle* vehicle) const {
        if (!isAvailable()) return false;
        return spotType == vehicle->getType();
    }

    // Perform parking operation.
    bool parkVehicle(Vehicle* vehicle) {
        if (!canPark(vehicle)) {
            cout << "Cannot park vehicle at Spot " << spotId << " (Incompatible or Occupied)\n";
            return false;
        }
        parkedVehicle = vehicle;
        cout << vehicle->getNumber() << " (" << vehicleTypeToString(vehicle->getType()) 
             << ") successfully parked at Spot " << spotId << "\n";
        return true;
    }

    // Remove the vehicle from this spot.
    void removeVehicle() {
        if (parkedVehicle == nullptr) {
            cout << "Spot " << spotId << " is already empty.\n";
            return;
        }
        cout << parkedVehicle->getNumber() << " removed from Spot " << spotId << "\n";
        parkedVehicle = nullptr;
    }

    Vehicle* getParkedVehicle() const { return parkedVehicle; }
    string getSpotId() const { return spotId; }
};

/*
================================================================================
                             PARKING FLOOR
================================================================================
*/
class ParkingFloor {
private:
    int floorNumber;
    vector<ParkingSpot*> parkingSpots; // Owned and cleaned up by the floor

public:
    ParkingFloor(int floorNum) : floorNumber(floorNum) {}

    // Clean up allocated parking spots to prevent memory leaks (Good C++ practice).
    ~ParkingFloor() {
        for (ParkingSpot* spot : parkingSpots) {
            delete spot;
        }
    }

    // Disable copy constructor/assignment to prevent double deletion of spots.
    ParkingFloor(const ParkingFloor&) = delete;
    ParkingFloor& operator=(const ParkingFloor&) = delete;

    void addSpot(ParkingSpot* spot) {
        parkingSpots.push_back(spot);
    }

    // Search for the first compatible, available spot.
    ParkingSpot* findAvailableSpot(const Vehicle* vehicle) {
        for (ParkingSpot* spot : parkingSpots) {
            if (spot->canPark(vehicle)) {
                return spot;
            }
        }
        return nullptr;
    }

    // Attempt to park a vehicle on this floor.
    bool parkVehicle(Vehicle* vehicle) {
        ParkingSpot* spot = findAvailableSpot(vehicle);
        if (spot == nullptr) return false;
        return spot->parkVehicle(vehicle);
    }

    // Scan spots to locate and remove the given vehicle.
    bool removeVehicle(const Vehicle* vehicle) {
        for (ParkingSpot* spot : parkingSpots) {
            if (spot->getParkedVehicle() == vehicle) {
                spot->removeVehicle();
                return true;
            }
        }
        return false;
    }

    int getFloorNumber() const { return floorNumber; }
};

/*
================================================================================
                              PARKING LOT
================================================================================
*/
class ParkingLot {
private:
    vector<ParkingFloor*> floors; // Owned and cleaned up by the parking lot

public:
    ParkingLot() = default;

    // Clean up allocated floors to prevent memory leaks.
    ~ParkingLot() {
        for (ParkingFloor* floor : floors) {
            delete floor;
        }
    }

    // Disable copy constructor/assignment to prevent double deletion.
    ParkingLot(const ParkingLot&) = delete;
    ParkingLot& operator=(const ParkingLot&) = delete;

    void addFloor(ParkingFloor* floor) {
        floors.push_back(floor);
    }

    // Search floors sequentially to park the vehicle.
    bool parkVehicle(Vehicle* vehicle) {
        for (ParkingFloor* floor : floors) {
            if (floor->parkVehicle(vehicle)) {
                cout << "Vehicle parked on Floor " << floor->getFloorNumber() << "\n";
                return true;
            }
        }
        cout << "No suitable parking spot found for vehicle: " << vehicle->getNumber() << "\n";
        return false;
    }

    // Search floors sequentially to locate and remove the vehicle.
    bool removeVehicle(const Vehicle* vehicle) {
        for (ParkingFloor* floor : floors) {
            if (floor->removeVehicle(vehicle)) {
                return true;
            }
        }
        return false;
    }
};

/*
================================================================================
                             TICKET
================================================================================
*/
class Ticket{
    private:
    string TicketId;
    Vehicle* vehicle;
    ParkingSpot* parkingspot;
    time_t entryTime;
    time_t exitTime;
    public:
    Ticket(
        string id,
        Vehicle* vehicle,
        ParkingSpot* spot
    );
    string getTicketId(){
        return TicketId;
    }
    Vehicle* getVehicle(){
        return vehicle;
    }
    ParkingSpot* getParkingSpot(){
        return parkingspot;
    }
    time_t getEntryTime(){
        return entryTime;
    }
    time_t getExitTime(){
        return exitTime;
    }
};
/*
================================================================================
                                 FEE CALCULATOR
================================================================================
*/
class FeeStrategy{
public:
    virtual double getHourlyRate(VehicleType type) = 0;
    virtual ~FeeStrategy() = default;
};
class normalPricing :public FeeStrategy{
    public:
    double getHourlyRate(VehicleType type){
        switch(type){
            case VehicleType::BIKE:
                return 10;
            case VehicleType::CAR:
                return 20;
            case VehicleType::TRUCK:
                return 30;
        }
        return 0;
    }
};
class WeekendPricing :public FeeStrategy{
    public:
    double getHourlyRate(VehicleType type){
        switch(type){
            case VehicleType::BIKE:
                return 15;
            case VehicleType::CAR:
                return 25;
            case VehicleType::TRUCK:
                return 35;
        }
        return 0;
    }
};
class feeCalculator{
    private:
    FeeStrategy* statergy;
    public:
    feeCalculator(FeeStrategy* statergy){
        statergy = statergy;
    }
    double calculateFee(Ticket* Ticket){
        Vehicle* vehicle = Ticket->getVehicle();
        time_t entryTime = Ticket->getEntryTime();
        time_t exitTime = Ticket->getExitTime();
        double hours = difftime(exitTime, entryTime) / 360.00;
        double rate = statergy->getHourlyRate(vehicle->getType())*hours;
        return rate;
    }
};
/*
===============================================================================
                                 DRIVER CODE
================================================================================
- Demonstrates creation, configuration, parking, and removal flows.
- ParkingLot and ParkingFloor automatically clean up their spots and floors.
*/
int main() {
    // Create vehicle instances on the stack (lifetimes managed automatically)
    Vehicle bike("GJ01-BK-1111", VehicleType::BIKE);
    Vehicle car("GJ01-CR-2222", VehicleType::CAR);
    Vehicle truck("GJ01-TR-3333", VehicleType::TRUCK);

    // Instantiate ParkingLot (allocations will be cleaned up on destruction)
    ParkingLot lot;

    // Create a Floor and add ParkingSpots (ownership is passed to the Floor)
    ParkingFloor* floor1 = new ParkingFloor(1);
    floor1->addSpot(new ParkingSpot("B101", VehicleType::BIKE));
    floor1->addSpot(new ParkingSpot("C101", VehicleType::CAR));
    floor1->addSpot(new ParkingSpot("T101", VehicleType::TRUCK));

    // Add Floor to the Lot (ownership is passed to the ParkingLot)
    lot.addFloor(floor1);

    cout << "\n===== PARKING VEHICLES =====\n";
    lot.parkVehicle(&bike);
    lot.parkVehicle(&car);
    lot.parkVehicle(&truck);

    cout << "\n===== REMOVING CAR =====\n";
    lot.removeVehicle(&car);

    return 0;
}