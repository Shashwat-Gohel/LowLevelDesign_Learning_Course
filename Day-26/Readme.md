# Day 26 - Cab Booking System (Uber / Ola) - LLD Interview

---

## Problem Statement

Design a Cab Booking System where a user can request a ride, get matched to a driver, complete the trip, and make payment.

---

## What this system needs to do (Requirements)

### User can:
- Request a ride from source to destination
- Cancel a ride before it starts
- Make payment after the ride

### Driver can:
- Accept a ride request
- Start the trip
- Complete the trip

### System must:
- Match a driver to the user
- Track ride status (requested, accepted, in progress, completed, cancelled)
- Calculate the fare based on distance
- Support multiple payment methods (card, UPI, wallet)

---

## How to identify entities (the classes you need)

| Entity | What it represents |
|---|---|
| User | The person requesting a ride |
| Driver | The person who drives |
| Vehicle | The cab used for the ride |
| Ride | One trip from source to destination |
| Payment | The payment record after a ride completes |
| RideService | Orchestrates matching and ride flow |

---

## Relationships between classes

### Association (they know each other, but neither owns the other)
- User and Ride: A user requests a ride. A ride belongs to one user.
- Driver and Ride: A driver accepts a ride. A ride belongs to one driver.
- Ride and Payment: A payment is made for a ride.

### Aggregation (parent can exist without child)
- Driver has a Vehicle: The vehicle can exist independently. If a driver leaves the platform, the vehicle record still exists.

### Inheritance (is-a relationship)
- Vehicle is the base class.
- Bike, Sedan, SUV all extend Vehicle.
- This allows fare calculation to differ by vehicle type.

---

## Design Patterns used and why

### Strategy Pattern (for Fare Calculation)

**Problem:** Fare depends on vehicle type, time of day, surge pricing, etc. You do not want to write `if (type == "SURGE")` inside the Ride class. That breaks OCP.

**Solution:** Create a `FareStrategy` abstract class with a `calculateFare()` method. Each strategy is a separate class.

```
FareStrategy (abstract)
    |
    |--- NormalFare       (base rate per km)
    |--- SurgeFare        (1.5x multiplier during peak hours)
    |--- NightFare        (extra charge after midnight)
```

**How it works:** When a Ride is created, you inject the correct FareStrategy. The Ride calls `fareStrategy->calculateFare(distance)`. Adding a new fare type means adding a new class, not editing existing code.

### Factory Pattern (optional, for Vehicle creation)

**Problem:** You do not want the RideService to do `new Sedan(...)` directly. That is a hard dependency.

**Solution:** A `VehicleFactory::createVehicle("SEDAN")` returns the right Vehicle subclass.

---

## SOLID Principles — what they mean and where they apply here

### SRP (Single Responsibility Principle)
Each class does one job.
- `User` only holds user data.
- `Driver` only holds driver data.
- `Ride` only tracks trip details.
- `RideService` only handles the booking flow.
- `FareStrategy` only calculates fare.

If Ride also sent notifications and calculated fare and processed payment, that would be a violation.

### OCP (Open/Closed Principle)
Open for extension, closed for modification.
- To add NightFare: create `NightFare : public FareStrategy`. You do not touch Ride or RideService.

### LSP (Liskov Substitution Principle)
Subclasses must be usable wherever the parent is expected.
- Anywhere `FareStrategy*` is used, you can pass `NormalFare*` or `SurgeFare*` safely.
- Anywhere `Vehicle*` is used, you can pass `Sedan*` or `SUV*` safely.

### ISP (Interface Segregation Principle)
Do not force a class to implement what it does not need.
- `FareStrategy` only has `calculateFare()`. It does not have payment or notification methods mixed in.

### DIP (Dependency Inversion Principle)
High-level classes depend on abstractions, not concrete types.
- `Ride` depends on `FareStrategy*`, not on `NormalFare` directly.
- `RideService` depends on `Payment*`, not on `CardPayment` directly.

---

## Class Diagram (text form)

```
User -----> Ride <----- Driver
              |
              |---> FareStrategy (abstract)
              |          |--- NormalFare
              |          |--- SurgeFare
              |
              |---> Payment (abstract)
                        |--- CardPayment
                        |--- UPIPayment
                        |--- WalletPayment

Driver -----> Vehicle (abstract)
                  |--- Bike
                  |--- Sedan
                  |--- SUV

RideService    (orchestrates the full flow)
```

---

## Ride Status Flow

```
REQUESTED
    |
    v
ACCEPTED    (driver accepted)
    |
    v
IN_PROGRESS (driver started the trip)
    |
    v
COMPLETED   (trip done, payment collected)

OR

CANCELLED   (user or driver cancelled before start)
```

---

## Booking Flow (step by step)

```
1. User requests a ride (source, destination, vehicle type)
2. RideService finds an available driver with matching vehicle type
3. Driver accepts the ride → status becomes ACCEPTED
4. Driver starts the trip → status becomes IN_PROGRESS
5. Driver completes the trip → fare is calculated using FareStrategy
6. Payment is processed
7. Ride status becomes COMPLETED
8. Receipt is shown to user
```

---

## Concurrency note (important for interviews)

**Problem:** Two users can request a ride at the same time. Both might get matched to the same driver.

**Solution:**
- When assigning a driver, lock that driver's record with a mutex.
- Check `isAvailable` only inside the locked region.
- For SDE-1: saying "I would use a mutex around driver assignment" is sufficient.

---

## Summary — what this design shows

- OOP: Encapsulation, Inheritance, Polymorphism, Abstraction
- Relationships: Association, Aggregation, Inheritance
- Strategy Pattern: for pluggable fare calculation
- Factory Pattern: for creating vehicle objects
- SOLID: SRP, OCP, LSP, ISP, DIP
- Ride status state machine
- Concurrency awareness

This is the level expected at an SDE-1 Low-Level Design interview.
