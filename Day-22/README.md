# Day 22 - Parking Lot System: Ticketing & Pricing Strategies

## What I worked on
- Built on top of the physical parking lot model designed on Day 21.
- Implemented a **Ticket** domain entity to manage parking transaction sessions, entry/exit timestamps, and associations.
- Introduced the **Strategy Design Pattern** for calculating parking fees dynamically.
- Implemented a pricing system separating normal rates (`normalPricing`) from weekend rates (`WeekendPricing`).
- Added a `feeCalculator` coordinator class to resolve total costs based on the elapsed time of a ticket.

---

## The Daily Progress: Incremental Differences from Day 21
> **Note:** Designing a commercial Parking Lot system is a large-scale LLD task. Rather than coding everything at once, we split it step-by-step:
> 
> | Feature / Aspect | Day 21 (Core Layout) | Day 22 (Ticketing & Rates) |
> | :--- | :--- | :--- |
> | **Scope** | Structural Setup (Vehicles, Spots, Floors, Lots) | Transactional Logic & Fee Strategy Pattern |
> | **Billing / Fees** | None (Vehicles are parked/removed with no charge tracking) | Added abstract `FeeStrategy` context, `normalPricing`, and `WeekendPricing` |
> | **Audit Trails** | None | Added a `Ticket` entity to record entry, exit, spot, and vehicle details |
> | **Calculation** | None | Added `feeCalculator` running on time-difference logic |

---

## Design Patterns & LLD Concepts Added on Day 22

### 1. Strategy Design Pattern (Fee Calculation)
- **Problem:** Parking lot owners want to support multiple pricing strategies: regular hourly rates, weekend premiums, holiday rates, or vehicle-specific structures. Hardcoding nested `if-else` blocks inside the parking lot violates the **Open-Closed Principle (OCP)**.
- **Solution:** Defined an abstract interface `FeeStrategy` with a pure virtual method `getHourlyRate(VehicleType)`. 
- **Subclasses:**
  - `normalPricing`: Rates of 10/hr (Bike), 20/hr (Car), and 30/hr (Truck).
  - `WeekendPricing`: Premium rates of 15/hr (Bike), 25/hr (Car), and 35/hr (Truck).

### 2. Temporal State Tracking (Ticket Entity)
- A `Ticket` class aggregates the vehicle reference, the specific spot assigned, and stores standard `time_t` objects for `entryTime` and `exitTime`. This provides audit capabilities for payment processing.

---

## File-by-file explanation

### `ParkingSystem.cpp`
- **Inherited from Day 21:** The core classes (`Vehicle`, `ParkingSpot`, `ParkingFloor`, `ParkingLot`) remain structural foundations.
- **New Classes Added:**
  - `Ticket`: Declares member variables for ticket ID, vehicle reference, spot reference, entry time, and exit time.
  - `FeeStrategy`: An abstract base interface.
  - `normalPricing` & `WeekendPricing`: Concrete strategy subclasses.
  - `feeCalculator`: References a `FeeStrategy` to calculate final costs via `difftime()`.

---

## Common mistakes / C++ gotchas in Day 22 (Important Observations!)
> **Warning:** While the pricing structure was added, Day 22's code introduces a few classical OOP implementation bugs that must be resolved in future iterations:

1. **Shadowed Variable Bug in Constructor:**
   - In `feeCalculator`'s constructor, we see:
     ```cpp
     feeCalculator(FeeStrategy* statergy){
         statergy = statergy; // Bug!
     }
     ```
   - This assigns the constructor parameter to itself instead of modifying the member variable. It should be written as `this->statergy = statergy;` or use an initializer list: `feeCalculator(FeeStrategy* strategy) : statergy(strategy) {}`. (Also, note the slight typo in variable naming: `statergy` instead of `strategy`).

2. **Time Conversion Math Error:**
   - In `calculateFee`, the duration is computed as:
     ```cpp
     double hours = difftime(exitTime, entryTime) / 360.00;
     ```
   - Since `difftime()` returns values in seconds, dividing by `360.0` calculates the time in **6-minute units** rather than hours. To calculate actual hourly rates, it must divide by `3600.0` (60 seconds * 60 minutes).

3. **Incomplete Class Implementation (Missing Ticket Body):**
   - The constructor of the `Ticket` class:
     ```cpp
     Ticket(string id, Vehicle* vehicle, ParkingSpot* spot);
     ```
     is declared but has **no definition/body** in the code file, which would lead to a linker error if instantiated.

4. **Unintegrated Client Code (Main):**
   - The driver logic in `main()` still reflects Day 21's execution. It doesn't instantiate any `Ticket`, `FeeStrategy`, or `feeCalculator` objects.

---

## Summary
On **Day 22**, we introduced behavioral flexibility into our system using the **Strategy Design Pattern** for dynamic rates. The progress clearly separates structural layout (where vehicles live) from financial transactions (how long they stayed and what they owe).
