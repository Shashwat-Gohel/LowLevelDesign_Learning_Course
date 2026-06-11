# Parking Lot System - Complete LLD Interview Guide

## 📌 Problem Statement

Design a robust, scalable Low-Level Design (LLD) for a **Parking Lot System**.

The system must support the following core capabilities:
* **Multiple Floors:** Support for parking across multiple physical levels.
* **Multiple Parking Spots:** Different floors have multiple slots with specific capacities.
* **Different Vehicle Types:** Support for motorbikes, cars, trucks, etc.
* **Parking Tickets:** Allocating tickets with tracking details at entry.
* **Parking Fee Calculation:** Dynamically computing fees based on vehicle type and duration.
* **Vehicle Entry and Exit:** Seamless check-in and check-out workflows.

---

## 🧭 How to Answer in an LLD Interview

When an interviewer asks you to **"Design a Parking Lot System"**, **DO NOT** start writing classes immediately. Follow this structured roadmap to demonstrate deep low-level design thinking:

```mermaid
flowchart TD
    1(1. Requirement Clarification) --> 2(2. Entity Identification)
    2 --> 3(3. Responsibility Assignment)
    3 --> 4(4. Relationship Modeling)
    4 --> 5(5. Behavior Identification)
    5 --> 6(6. SOLID Analysis)
    6 --> 7(7. Design Pattern Discussion)
    7 --> 8(8. Class Design)
    8 --> 9(9. Complete Code Implementation)
```

---

## 🛠️ Step 1: Requirement Clarification

Before writing any code, clarify the scope with your interviewer. Below are standard questions and target assumptions for an MVP:

| Scope/Category | Interviewer Question | Target Assumption |
| :--- | :--- | :--- |
| **Vehicle Types** | Which vehicles should we support? | Motorbikes (Bikes), Cars, and Trucks. |
| **Parking Structure** | Does the parking lot contain a single floor or multiple floors? | Multiple Floors. |
| **Ticketing** | Should the system generate a ticket on entry? | Yes, ticket is generated on entry and scanned at exit. |
| **Fee Calculation** | How is the fee calculated? Is it flat, hourly, or vehicle-specific? | Yes, dynamic fee calculation based on duration and vehicle type. |
| **Reservations** | Do we need to support pre-booking/reservations? | No, spots are allocated on a first-come, first-served basis. |

---

## 🏷️ Step 2: Identify Entities

Extract entities by focusing on the **nouns** in the requirements. 

### Candidate Classes & Core Domains:
* **`ParkingLot`**: The top-level system coordinator.
* **`ParkingFloor`**: Represents a level containing parking spots.
* **`ParkingSpot`**: Represents an individual slot (typed by vehicle support).
* **`Vehicle`** *(Abstract)* $\rightarrow$ Derived types: **`Car`**, **`Bike`**, **`Truck`**.
* **`Ticket`**: Captures vehicle entry, spot assignment, and timestamps.
* **`Payment`**: Handles payment transactions.
* **`FeeCalculator`**: Handles calculation logic.

---

## 📋 Step 3: Responsibility Assignment

Ensure each class has a clear boundary and respects the **Single Responsibility Principle (SRP)**.

### `ParkingLot`
* **Responsibilities:**
  * Coordinates floors and tracks overall parking lot metadata.
  * Facilitates finding available spots.
  * Directs vehicle parking and removal actions.
* **❌ Should NOT:**
  * Calculate fees or process payments directly (delegated to separate modules to avoid violating SRP).

### `ParkingFloor`
* **Responsibilities:**
  * Manages collection of parking spots on the specific floor.
  * Tracks and updates spot availability counts.

### `ParkingSpot`
* **Responsibilities:**
  * Stores the state of the vehicle parked in it.
  * Updates its availability status (Occupied vs. Available).

### `Vehicle`
* **Responsibilities:**
  * Holds vehicle details (License Plate Number, Vehicle Type).

### `Ticket`
* **Responsibilities:**
  * Records entry timestamp, exit timestamp, spot location, and vehicle metadata.

### `FeeCalculator`
* **Responsibilities:**
  * Computes the parking fee based on ticket duration and the active fee strategy.

### `Payment`
* **Responsibilities:**
  * Processes payment transactions (Cash, Card, UPI, etc.) and updates ticket status.

---

## 🔗 Step 4: Relationship Modeling

Understanding and diagramming relationship cardinalities is crucial for showing senior-level maturity.

```mermaid
classDiagram
    class ParkingLot {
        -List~ParkingFloor~ floors
        +parkVehicle(Vehicle v)
        +removeVehicle(Vehicle v)
    }
    class ParkingFloor {
        -int floorNumber
        -List~ParkingSpot~ spots
    }
    class ParkingSpot {
        -int id
        -ParkingSpotType type
        -boolean isOccupied
        -Vehicle vehicle
    }
    class Vehicle {
        <<abstract>>
        -String licensePlate
        -VehicleType type
    }
    class Car
    class Bike
    class Truck
    class Ticket {
        -String ticketId
        -ParkingSpot spot
        -Vehicle vehicle
        -LocalDateTime entryTime
        -LocalDateTime exitTime
    }
    class FeeCalculator {
        +calculateFee(Ticket ticket, FeeStrategy strategy)
    }

    ParkingLot "1" o-- "*" ParkingFloor : Aggregation (Weak Ownership)
    ParkingFloor "1" *-- "*" ParkingSpot : Composition (Strong Ownership)
    ParkingSpot "1" --> "0..1" Vehicle : Association
    Ticket "*" --> "1" Vehicle : Association
    Ticket "*" --> "1" ParkingSpot : Association
    Vehicle <|-- Car : Inheritance (IS-A)
    Vehicle <|-- Bike : Inheritance (IS-A)
    Vehicle <|-- Truck : Inheritance (IS-A)
```

### Key Relationships Explained:
* **Association (Ticket ↔ Vehicle):** A ticket points to a vehicle. Both can exist independently outside of this specific action.
* **Aggregation (ParkingLot ↔ ParkingFloor):** A parking lot aggregates multiple floors. If a parking lot company closes down, the physical floors (building structure) can theoretically survive or be repurposed.
* **Composition (ParkingFloor ↔ ParkingSpot):** A floor physically owns spots. If a floor is demolished, all spots on that floor are destroyed.
* **Inheritance (Vehicle Base):** `Car`, `Bike`, and `Truck` extend the `Vehicle` base class using the `IS-A` relationship.

---

## ⚡ Step 5: Identify Behaviors

Actions and state changes within the system map to class methods:

* **`ParkingLot`**:
  * `parkVehicle(Vehicle v)`
  * `removeVehicle(Vehicle v)`
  * `findAvailableSpot(VehicleType type)`
* **`ParkingSpot`**:
  * `assignVehicle(Vehicle v)`
  * `removeVehicle()`
  * `isAvailable()`
* **`Ticket`**:
  * `generateTicket()`
* **`FeeCalculator`**:
  * `calculateFee(Ticket t, FeeStrategy strategy)`

---

## 🏛️ SOLID Principles Applied

Integrating SOLID principles elevates your design response during the interview:

### 1. Single Responsibility Principle (SRP)
* **`ParkingLot`** is only responsible for managing spot allocation/deallocation.
* **`FeeCalculator`** is isolated to only calculate parking fees.
* **`Payment`** is isolated to processing transaction actions.
* Each class has exactly **one reason to change**.

### 2. Open-Closed Principle (OCP)
* Future requirements (like adding support for `ElectricCar`, `Bus`, or `VIPVehicle`) can be fulfilled by creating new subclasses of `Vehicle` and `ParkingSpot` without modifying the core `ParkingLot` allocation code.

### 3. Liskov Substitution Principle (LSP)
* Subclasses like `Car`, `Bike`, and `Truck` can seamlessly substitute the parent `Vehicle` type anywhere in the allocation logic without breaking the program runtime.

### 4. Interface Segregation Principle (ISP)
* If the system expands, prefer split interfaces (e.g. `Parkable`, `Chargeable`, `Billable`) instead of a single fat interface containing all operations.

### 5. Dependency Inversion Principle (DIP)
* `ParkingLot` and `FeeCalculator` should depend on abstractions (e.g. a `FeeStrategy` interface) rather than concrete implementations (e.g. `CarFeeCalculator`, `BikeFeeCalculator`).

---

## 🎨 Design Patterns Used

### 1. Strategy Pattern (Crucial)
* **Problem:** Different vehicles have different fee structures, which may also change based on days (e.g. weekends, holidays, peak-hour surcharges).
* **Solution:** Create a `FeeStrategy` interface with concrete strategies:
  * `BikeFeeStrategy`
  * `CarFeeStrategy`
  * `TruckFeeStrategy`
  * `PeakHourFeeStrategy`
* **Benefits:** Adheres to **OCP**, making it easy to swap calculation policies at runtime.

### 2. Factory Pattern
* **Problem:** Instantiating subclass objects of type `Vehicle` directly inside the client logic couples it to concrete classes (`new Car()`, `new Bike()`).
* **Solution:** Delegate creation to a centralized `VehicleFactory`.
* **Benefits:** Promotes loose coupling and encapsulation of creation logic.

### 3. Singleton Pattern (Optional)
* Can be applied to utility managers like a `Logger` or `ConfigurationManager`, but should be kept out of the core domain models (`ParkingLot` or `ParkingSpot`) to allow testability and scalability.

---

## 🙋 Common Interview Follow-up Questions

### Q1: How would you support Electric Vehicles (EVs) and charging spots?
> Create an `ElectricVehicle` class extending `Vehicle` and design a specialized `ElectricParkingSpot` containing a `ChargingPoint` component. This adheres to the **Open-Closed Principle (OCP)** without changing core spot allocation.

### Q2: How would you support VIP Parking?
> Define a `VIPParkingSpot` class or associate a `SpotCategory` enum with spots. Integrate a `VIPFeeStrategy` to calculate premium rates.

### Q3: How would you support different pricing models (e.g., hourly, flat rate, flat + hourly)?
> Implement the **Strategy Pattern**. Use a polymorphic `FeeStrategy` context that accepts hours parked and returns the calculated price.

### Q4: How would you scale the design to support multiple parking lots?
> Introduce a high-level **`ParkingLotManager`** singleton that contains and routes requests to a collection of individual `ParkingLot` instances.

### Q5: Where should the fee calculation logic live?
> It should live strictly within `FeeCalculator` or dynamic `FeeStrategy` subclasses. Never hardcode fee logic within `ParkingLot` or `Ticket`, as this violates SRP.

---

## ⚠️ Common Mistakes to Avoid

> [!WARNING]
> **Mistake 1: The Monolithic ParkingLot Class**
> Making the `ParkingLot` class do everything (parking slots, payment processing, tickets, calculations). Ensure responsibilities are segregated (SRP).

> [!WARNING]
> **Mistake 4: Hardcoding Fee Calculations**
> Writing direct calculation methods within the vehicle or spot classes. Use the **Strategy Pattern** to keep pricing models clean and interchangeable.

> [!WARNING]
> **Mistake 3: Hardcoding Vehicle Type Checks**
> Using conditional logic like `if (vehicleType == "Car")` rather than using polymorphism and delegating specific behaviors to class designs.

> [!WARNING]
> **Mistake 2: Missing Ticket Object**
> Failing to create a `Ticket` domain object, making it impossible to audit entry/exit times, spots, or calculation structures cleanly.

---

## 🏁 Final Interview Summary

When asked to design a Parking Lot system, approach the problem sequentially:
1. **Clarify Requirements** (Vehicle types, structure, fees, reservations).
2. **Identify Entities** (Nouns: ParkingLot, Floor, Spot, Vehicle, Ticket).
3. **Assign Responsibilities** (SRP, separation of concerns).
4. **Model Relationships** (Aggregation, Composition, Association, Inheritance).
5. **Identify Behaviors** (Verbs: park, remove, calculate, pay).
6. **Apply SOLID Principles** (SRP, OCP, LSP, ISP, DIP).
7. **Apply Design Patterns** (Strategy, Factory).
8. **Design Classes and Implement Code**.

Following this comprehensive framework demonstrates structured LLD thinking and is exactly what interviewers look for in candidate performance.
