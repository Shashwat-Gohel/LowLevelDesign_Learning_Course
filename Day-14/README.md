# Day 14 - Strategy Design Pattern

## What I worked on
- Learned the **Strategy Design Pattern** (often spelled as *Stratergy* in class/file names here).
- Understood how to encapsulate a family of algorithms and make them interchangeable at runtime.
- Practiced implementing strategy pattern for discount systems, food delivery systems, and navigation apps.
- Learned how to avoid massive `switch-case` or `if-else` blocks when choosing behaviors.

---

## What Strategy Pattern means in simple words
- **Strategy Pattern** is used when we have multiple ways to perform a specific task (algorithms), and we want to decide **which way to use at runtime**.
- Instead of coding all algorithms inside a single class using `if-else`, we extract each algorithm into its own class.
- The client then passes the chosen "strategy" object to a coordinator (Context) which executes it.

---

## In very simple words
- **Without Strategy Pattern (Bad approach):**
  ```cpp
  class NavigationService {
  public:
      void calculateRoute(string mode) {
          if (mode == "Car") {
              // 50 lines of route calculation logic for Car
          } else if (mode == "Bike") {
              // 50 lines of route calculation logic for Bike
          } else if (mode == "Walk") {
              // 50 lines of route calculation logic for Foot
          }
      }
  };
  ```

- **With Strategy Pattern (Good approach):**
  ```cpp
  NavigationService service(new BikeRoute());
  service.calculateRoute(); // Automatically runs Bike route logic!
  ```

---

## Why this pattern is needed
- **Open-Closed Principle (OCP):** If we need to add a new option (e.g., transit route or premium discount), we shouldn't modify the existing service class. With Strategy, we just create a new strategy class.
- **Single Responsibility Principle (SRP):** Each route/discount logic gets its own class, making debugging and maintenance much easier.
- **Cleanliness:** Avoids huge, hard-to-read `if-else` or `switch-case` blocks.

---

## Main idea of Strategy Pattern
The pattern contains 3 main parts:

### 1) Strategy Interface (Base Class)
- Defines a common interface for all supported algorithms.
- Example:
  - `DiscountStrategy`
  - `DeliveryStratergy`
  - `NavigationStrategy`

### 2) Concrete Strategies (Derived Classes)
- Implement the actual algorithms/behaviors.
- Example:
  - `NoDiscount`, `FestivalDiscount`, `PremiumUserDiscount`
  - `NormalDelivery`, `ExpressDelivery`, `PremiumDelivery`
  - `CarRoute`, `BikeRoute`, `WalkRoute`

### 3) Context Class (Service/Coordinator)
- Contains a pointer to the Strategy interface.
- Executes the algorithm via the Strategy pointer.
- Can allow changing the strategy at runtime.
- Example:
  - `DiscountService`
  - `DeliveryService`
  - `NavigationService`

---

## Real-life example
Think of a **GPS Navigation App** (like Google Maps):
- You enter a destination.
- You can choose to go by **Car**, **Bike**, **Public Transit**, or **Foot**.
- The map app does not change entirely; it only swaps out the **route calculation algorithm** depending on what you selected.
- Car, Bike, and Walk are the **Concrete Strategies**, and the Maps App is the **Context**.

---

## General structure
```cpp
// 1. Strategy Interface
class Strategy {
public:
    virtual void execute() = 0;
    virtual ~Strategy() = default;
};

// 2. Concrete Strategies
class ConcreteStrategyA : public Strategy {
public:
    void execute() override {
        cout << "Executing algorithm A" << endl;
    }
};

class ConcreteStrategyB : public Strategy {
public:
    void execute() override {
        cout << "Executing algorithm B" << endl;
    }
};

// 3. Context
class Context {
private:
    Strategy* strategy; // Pointer to base Strategy interface
public:
    Context(Strategy* strat) : strategy(strat) {}
    
    void setStrategy(Strategy* strat) { // Optional: change strategy at runtime
        strategy = strat; 
    }
    
    void run() {
        strategy->execute();
    }
};
```

---

## File-by-file explanation

### `DiscountStratergy.cpp`
- **Topic:** E-commerce/Billing Discount System.
- **Strategy Interface:** `DiscountStrategy` with `virtual int applyDiscount(int amount)`.
- **Concrete Strategies:**
  - `NoDiscount` (returns amount as-is)
  - `FestivalDiscount` (gives 5% discount)
  - `PremiumUserDiscount` (gives 10% discount)
- **Context:** `DiscountService`
- **Main Flow:**
  1. Create `PremiumUserDiscount` object.
  2. Pass it to `DiscountService` constructor.
  3. Call `service.applyDiscount(1000)` which prints the final discounted amount (`900`).

---

### `FoodDeliverySystem.cpp`
- **Topic:** Food delivery service speeds and tiers.
- **Strategy Interface:** `DeliveryStratergy` (note the spelling in the code: `DeliveryStratergy`) with `virtual void deliver()`.
- **Concrete Strategies:**
  - `NormalDelivery`
  - `ExpressDelivery`
  - `PremiumDelivery`
- **Context:** `DeliveryService`
- **Main Flow:**
  1. Instantiates `DeliveryService` with `ExpressDelivery`.
  2. Calls `service.deliver()`, printing `"Order has an Express Delivery Service"`.

---

### `NavigationStratergy.cpp`
- **Topic:** Map navigation route calculations.
- **Strategy Interface:** `NavigationStrategy` (class name is spelled correctly here, though file name has `Stratergy`) with `virtual void calculateRoute()`.
- **Concrete Strategies:**
  - `CarRoute`
  - `BikeRoute`
  - `WalkRoute`
- **Context:** `NavigationService`
- **Main Flow:**
  1. Instantiates `NavigationService` with `BikeRoute`.
  2. Calls `service.calculateRoute()`, printing `"Calculating Route for Bike..."`.

---

## How to write Strategy Pattern step by step

### Step 1: Create the Strategy Interface
Ensure there is a virtual destructor for safe cleanup.
```cpp
class Strategy {
public:
    virtual void doWork() = 0;
    virtual ~Strategy() = default;
};
```

### Step 2: Create Concrete Strategies
Implement the interface for each behavior.
```cpp
class BehaviorOne : public Strategy {
public:
    void doWork() override {
        // Implement logic
    }
};
```

### Step 3: Create the Context Class
Hold a pointer to the Strategy interface and call its method.
```cpp
class Context {
private:
    Strategy* strat;
public:
    Context(Strategy* s) : strat(s) {}
    void performAction() {
        strat->doWork();
    }
};
```

### Step 4: Instantiation in `main()`
Pass the desired concrete strategy object to the Context.
```cpp
int main() {
    Context ctx(new BehaviorOne());
    ctx.performAction();
    // Remember to delete raw pointers in production code!
    return 0;
}
```

---

## Benefits of Strategy Pattern
1. **Easy to add new behaviors:** Simply write a new class inheriting from the Strategy interface.
2. **Interchangeable at runtime:** You can write a method to swap the strategy pointer dynamically.
3. **Avoids inheritance bloat:** Instead of making many Context subclasses, you combine the Context with different Strategy components.
4. **Isolates implementation details:** The client only deals with the Context and high-level Strategy.

---

## Common mistakes / gotchas
- **Spelling Inconsistencies:** Watch out for spelling differences in files:
  - `DiscountStratergy.cpp` contains class `DiscountStrategy`.
  - `NavigationStratergy.cpp` contains class `NavigationStrategy`.
  - `FoodDeliverySystem.cpp` contains class `DeliveryStratergy`.
- **Memory Leaks:** Since raw pointers are passed to the Context (`new PremiumUserDiscount()`), make sure to delete them or use modern C++ smart pointers (`std::unique_ptr` or `std::shared_ptr`) in production to avoid leaks.
- **Overkill for simple tasks:** If you only have one or two options that never change, Strategy pattern might add unnecessary classes and complexity.

---

## Summary
The **Strategy Design Pattern** delegates work from a Context class to interchangeable Strategy classes, making the code highly extensible, adhering to **OCP** and **SRP**, and eliminating messy branching conditions.
