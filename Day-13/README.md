# Day 13 - Factory Design Pattern

## What I worked on
- Learned the **Factory Design Pattern**.
- Understood how to create objects without directly using `new` in the main client code.
- Practiced factory examples with payments, notifications, delivery vehicles, and shapes.
- Learned why factory is useful when object type changes based on input.

## What Factory Pattern means in simple words
- Factory Pattern is used when we want one special class or method to decide **which object should be created**.
- Instead of creating objects directly in `main()` or client code, we ask the factory to create the correct object for us.

## In very simple words
- Do not write:
```cpp
UPIPayment* p = new UPIPayment();
```

- Write:
```cpp
Payment* p = PaymentFactory::createPayment("UPI");
```

That means:
- client says what it wants
- factory decides which object to create

## Why this pattern is needed
- Sometimes object creation depends on a value like:
  - payment type
  - notification type
  - vehicle type
  - shape type

- If we keep writing `if-else` object creation logic in `main()` again and again, code becomes messy.
- Factory moves that creation logic into one separate place.

## Main idea of Factory Pattern
Factory Pattern usually has 3 parts:

### 1) Product
- This is the common base class or interface.
- Example:
  - `Payment`
  - `Notification`
  - `Vehicles`
  - `ShapeApp`

### 2) Concrete Products
- These are the real classes created by the factory.
- Example:
  - `UPIPayment`, `CardPayment`, `WalletPayment`
  - `EmailService`, `SMSService`, `WhatsappService`
  - `Bike`, `Car`, `Scooter`
  - `Circle`, `Square`, `Rectangle`

### 3) Factory
- This class has a method that creates the correct object.
- Example:
  - `PaymentFactory`
  - `NotificationFactory`
  - `VehicleFactory`
  - `ShapeFactory`

## Real-life example
- Think of a food court token machine.
- You select pizza, burger, or sandwich.
- The machine does not cook food itself.
- It only takes your input and sends the request to create the right order.

Factory works in the same way:
- you give input
- factory checks input
- factory returns the correct object

## General structure
```cpp
class Product {
public:
    virtual void use() = 0;
    virtual ~Product() = default;
};

class ProductA : public Product {
public:
    void use() override {
        cout << "Using Product A" << endl;
    }
};

class ProductB : public Product {
public:
    void use() override {
        cout << "Using Product B" << endl;
    }
};

class Factory {
public:
    static Product* createProduct(string type) {
        if (type == "A") {
            return new ProductA();
        }
        if (type == "B") {
            return new ProductB();
        }
        return nullptr;
    }
};
```

## How it works
- Client asks factory for an object.
- Factory checks the `type`.
- Factory creates the correct concrete class.
- Client uses the object through the base class pointer.

## File-by-file explanation

### `FactoryPattern1.cpp`
- This file shows factory pattern using a payment example.

### Classes in this file
- `Payment`
  - base class
  - has virtual function `pay(int amount)`
- `UPIPayment`
- `CardPayment`
- `WalletPayment`
  - these are concrete payment classes
- `PaymentFactory`
  - creates the correct payment object

### Factory method
```cpp
static Payment* createPayment(string type)
```

- If type is `"UPI"`, it returns `new UPIPayment()`
- If type is `"Card"`, it returns `new CardPayment()`
- If type is `"Wallet"`, it returns `new WalletPayment()`

### `main()` flow
1. Ask factory to create payment object.
2. Store it in `Payment*`.
3. Call `pay(3000)`.

### Main learning
- `main()` does not know object creation details.
- Factory handles object creation.

## `NotificationFactory.cpp`
- This file applies the same pattern for sending notifications.

### Classes in this file
- `Notification`
  - base class
  - has `send()`
- `EmailService`
- `SMSService`
- `WhatsappService`
  - concrete notification classes
- `NotificationFactory`
  - returns the correct notification object

### Factory method
```cpp
static Notification* sendNotification(string type)
```

### `main()` flow
1. Factory is asked for `"SMS"`
2. It returns `SMSService`
3. `notification->send()` is called

### Main learning
- Client code works with `Notification*`
- It does not need to directly create `SMSService`

## `FoodDeliverySystem.cpp`
- This file uses factory pattern for food delivery vehicles.

### Classes in this file
- `Vehicles`
  - base class
  - has `deliver()`
- `Bike`
- `Car`
- `Scooter`
  - concrete vehicle classes
- `VehicleFactory`
  - creates the needed vehicle object

### Factory method
```cpp
static Vehicles* startdelivery(string type)
```

### `main()` flow
1. Factory is asked for `"Bike"`
2. Factory returns `Bike`
3. `vehicle->deliver()` is called

### Main learning
- Delivery method can change without changing the client structure.

## `ShapeDrawingApp.cpp`
- This file uses factory pattern for shape drawing.

### Classes in this file
- `ShapeApp`
  - base class
  - has `draw()`
- `Circle`
- `Square`
- `Rectangle`
  - concrete shape classes
- `ShapeFactory`
  - returns the correct shape object

### Factory method
```cpp
static ShapeApp* drawShape(string type)
```

### `main()` flow
1. Factory is asked for `"Square"`
2. Factory returns `Square`
3. `shape->draw()` is called

### Main learning
- Object creation is separated from object usage.

## How to write Factory Pattern step by step

### Step 1: Create base class
```cpp
class Payment {
public:
    virtual void pay(int amount) = 0;
    virtual ~Payment() = default;
};
```

- This gives a common interface for all payment types.

## Step 2: Create concrete classes
```cpp
class UPIPayment : public Payment {
public:
    void pay(int amount) override {
        cout << "Paying via UPI" << endl;
    }
};
```

- Create other classes in the same way like `CardPayment` and `WalletPayment`.

## Step 3: Create factory class
```cpp
class PaymentFactory {
public:
    static Payment* createPayment(string type) {
        if (type == "UPI") return new UPIPayment();
        if (type == "Card") return new CardPayment();
        if (type == "Wallet") return new WalletPayment();
        return nullptr;
    }
};
```

- This is the place where object creation logic lives.

## Step 4: Use factory in `main()`
```cpp
int main() {
    Payment* payment = PaymentFactory::createPayment("UPI");
    payment->pay(3000);
    return 0;
}
```

## How to write `main()` for Factory Pattern
This is the easiest way to remember it:

### `main()` has 3 steps
1. Ask factory for the object.
2. Store it in base class pointer.
3. Use the object.

### Example
```cpp
int main() {
    Notification* notification = NotificationFactory::sendNotification("SMS");
    notification->send();
    return 0;
}
```

## What is happening here
- `NotificationFactory::sendNotification("SMS")`
  - factory checks the string
  - creates `SMSService`
  - returns it as `Notification*`

- `notification->send()`
  - calls the correct derived class method

## Easiest way to think about `main()`
- `main()` should focus on using objects
- factory should focus on creating objects

So:
- factory creates
- client uses

## Why base class pointer is used
Example:
```cpp
Payment* payment = PaymentFactory::createPayment("Card");
```

- The exact object may be `CardPayment`, `UPIPayment`, or `WalletPayment`
- But all of them are a kind of `Payment`
- So we can store them in `Payment*`
- This is polymorphism

## What if invalid input is passed
Most factory methods in your Day 13 files do this:
```cpp
return nullptr;
```

- That means no valid object was created.
- In real programs, we should check for `nullptr` before using the object.

### Safer example
```cpp
int main() {
    Payment* payment = PaymentFactory::createPayment("UPI");

    if (payment != nullptr) {
        payment->pay(3000);
    }

    return 0;
}
```

## Benefits of Factory Pattern
- Hides object creation logic.
- Keeps client code simple.
- Reduces direct dependency on concrete classes.
- Makes code easier to extend.
- Helps organize creation logic in one place.
- Works very well with polymorphism.

## Why Factory Pattern is useful
Without factory:
- client needs to know every concrete class
- client creates objects directly
- object creation code gets repeated

With factory:
- client only asks for what it wants
- factory decides what to create
- code becomes cleaner

## Factory Pattern and OCP
- Factory Pattern supports OCP in many cases.
- You can add new product types by adding a new class and updating factory logic.
- The client code often stays unchanged.

### Example
- Add `CryptoPayment`
- Update `PaymentFactory`
- `main()` can stay the same style

## Factory Pattern and DIP
- Factory Pattern helps reduce direct dependency on concrete classes.
- Client mostly depends on abstraction like `Payment*` or `Notification*`
- That makes the design cleaner.

## Common mistakes students make

### Mistake 1: Creating object directly in `main()`
```cpp
UPIPayment* p = new UPIPayment();
```

- This works, but then factory pattern is not being used.

### Mistake 2: Returning concrete type instead of base type
```cpp
static UPIPayment* createPayment(string type)
```

- This is not flexible.
- Better to return `Payment*`

### Mistake 3: Forgetting virtual destructor
- Base classes used polymorphically should have virtual destructors.

### Mistake 4: Not checking invalid type
- If input is wrong and factory returns `nullptr`, direct use can crash the program.

### Mistake 5: Mixing creation and usage everywhere
- Factory pattern works best when creation logic stays in one place.

## Quick revision checklist
- Is there a common base class?
- Are there multiple concrete classes?
- Is there a factory method that creates the correct object?
- Is client using base class pointer or reference?
- Is object creation hidden from the client?

## Very short memory version
- One base class
- Many derived classes
- One factory method
- Client asks, factory creates

## Summary
- `FactoryPattern1.cpp` uses factory pattern for payment methods.
- `NotificationFactory.cpp` uses factory pattern for notifications.
- `FoodDeliverySystem.cpp` uses factory pattern for delivery vehicles.
- `ShapeDrawingApp.cpp` uses factory pattern for shape drawing.
- In all files, the factory creates the object and the client uses it through a base class pointer.

If you remember one line, remember this:

**Factory Pattern means object creation is handled by a factory instead of being done directly in client code.**
