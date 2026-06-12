# Day 21 - Parking Lot System: Core Structure & Domain Modeling

## What I worked on
- Started the implementation of a **Parking Lot System**—a classic, high-frequency LLD interview problem.
- Designed and coded the foundational physical structure of a parking lot: **Vehicles**, **Parking Spots**, **Parking Floors**, and the **Parking Lot coordinator**.
- Practiced core OOP design principles including Encapsulation, Composition & Aggregation, Inheritance, and the Single Responsibility Principle (SRP).
- Handled clean C++ memory management principles (virtual destructors, deleting dynamic sub-objects, and disabling copying behavior to avoid pointer double-deletion).

---

## The Daily Progress: Why is this split across multiple days?
> [!IMPORTANT]
> A **Parking Lot System** is a complex, multi-layered problem with many moving parts (layout, spot allocation, ticketing, fee strategies, payment gateways, exit checks, and concurrency control).
> 
> Trying to build the entire system in one go often results in a massive, monolithic class (violating SRP) or code filled with bugs. To manage this complexity, the implementation is split incrementally:
> - **Day 20:** Clarified requirements, identified entities, drew relationship class diagrams, and discussed design patterns.
> - **Day 21 (This Day):** Coded the core structural layers (the physical setup of the lot, floors, spots, and vehicle types) to establish a clean, compile-ready object skeleton.
> - **Day 22 (Next Day):** Extended the system by adding transactional capabilities: tickets, fee strategy interfaces, and pricing engines.

---

## Core OOP & SOLID Concepts Implemented

### 1. Structure Composition & Aggregation
- **Composition (Floor ↔ Spot):** A `ParkingFloor` physically owns its `ParkingSpot` collection. If the floor is destroyed, the spots on it must also be deleted.
- **Aggregation (Lot ↔ Floor):** A `ParkingLot` aggregates multiple `ParkingFloor` levels.

### 2. Single Responsibility Principle (SRP)
- **`Vehicle`**: Only holds identification and type details of a vehicle.
- **`ParkingSpot`**: Responsible only for tracking availability and checking compatibility with a vehicle type.
- **`ParkingFloor`**: Manages the list of spots on a specific level and locates the first available spot.
- **`ParkingLot`**: High-level orchestrator that searches floors sequentially to delegate parking/removal actions.

### 3. Inheritance & Polymorphism
- The `Vehicle` base class is set up with a virtual destructor, allowing future extensions (`Car`, `Bike`, `Truck`) to safely derive from it.

---

## File-by-file explanation

### `ParkingLotImplementation.cpp`
- **Classes Defined:**
  - `Vehicle`: Encapsulates a license number and a `VehicleType` (BIKE, CAR, TRUCK).
  - `ParkingSpot`: Stores its ID, spot type, and a pointer to the parked `Vehicle`. Includes utility methods `isAvailable()`, `canPark()`, `parkVehicle()`, and `removeVehicle()`.
  - `ParkingFloor`: Contains a list of `ParkingSpot*` pointers. Provides spot search logic based on compatibility.
  - `ParkingLot`: Contains a list of `ParkingFloor*` pointers. Sequential search strategy for check-in/check-out.
- **Driver Code:**
  - Configures a single floor containing bike, car, and truck spots.
  - Demonstrates parking three vehicles and successfully removing the car.

---

## Common mistakes / C++ gotchas in Day 21
- **Memory Leaks:** Allocating `ParkingFloor` and `ParkingSpot` objects on the heap requires clean destructor management. If you delete a `ParkingFloor` without deleting the spots inside its vector, or delete a `ParkingLot` without deleting its floors, memory leaks occur.
- **Double-Free Pointer Crashes:** In C++, if a class holding heap-allocated pointers is copied by value, both copies will point to the same address. When they go out of scope, both will try to delete the same pointers.
  - *Fix implemented:* Explicitly delete copy constructors and assignment operators for safety:
    ```cpp
    ParkingFloor(const ParkingFloor&) = delete;
    ParkingFloor& operator=(const ParkingFloor&) = delete;
    ```
- **Hardcoded Assignment Strategy:** The logic for finding a spot is hardcoded to sequential search (`findAvailableSpot`). In a real interview, you should mention the **Strategy Pattern** here to make assignment rules dynamic (e.g., nearest spot first, lowest floor first).

---

## Summary
On **Day 21**, we established the clean, leak-free object-oriented foundation of the parking lot structure. The logic focuses entirely on physical parking allocation without worrying about billing or ticket management.
