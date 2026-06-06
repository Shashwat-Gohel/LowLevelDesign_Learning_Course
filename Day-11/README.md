# Day 11 - Dependency Inversion Principle (DIP)

## What I worked on
- Learned the **Dependency Inversion Principle (DIP)** from the SOLID principles.
- Understood why one class should not directly depend on a specific concrete class when it can depend on an abstraction instead.
- Practiced refactoring designs using interfaces and runtime dependency passing.
- Solved examples using notifications, payments, and ticket booking.

## Why this topic feels confusing at first
- DIP often sounds difficult because of the words **dependency**, **inversion**, and **abstraction**.
- But the real idea is simple:
- A high-level class should not be tightly tied to one low-level class.
- Instead, both should work through a common interface.

### In very simple words
- Do not write code like: "This service can work only with Email."
- Write code like: "This service can work with anything that behaves like a Notification."

That is the heart of DIP.

## The official idea of DIP
- High-level modules should not depend on low-level modules. Both should depend on abstractions.
- Abstractions should not depend on details. Details should depend on abstractions.

## Meaning of these words in simple language
### 1) High-level module
- This is the class that contains the main business logic.
- It decides **what work should happen**.
- Example:
  - `OrderService`
  - `PaymentProcess`
  - `BookingService`

### 2) Low-level module
- This is the class that does a specific small task.
- It handles **how the work is done**.
- Example:
  - `EmailService`
  - `UPIPayment`
  - `CardPayment`
  - `WalletPayment`

### 3) Abstraction
- This is usually an interface or abstract base class.
- It defines **what operation is available**, but not the exact internal implementation.
- Example:
  - `Notification`
  - `Payment`

## Why "Inversion" is used
- In bad design, the main class directly creates or directly depends on a concrete helper class.
- In DIP, that dependency direction changes.
- Now the concrete helper class implements an abstraction, and the main class also depends on that abstraction.

### Bad dependency direction
`OrderService -> EmailService`

- `OrderService` is stuck with email only.

### Good dependency direction after DIP
`OrderService -> Notification`
`EmailService -> Notification`

- Now `OrderService` does not care whether the notification is Email, SMS, Push, or WhatsApp.

## The easiest real-life example
- Think about a phone charger cable.
- Your phone does not want to know the full internal details of the electricity system.
- It only expects a valid charging interface.
- If the charger follows that interface, the phone can use it.

In the same way:
- `OrderService` should not care about `EmailService` details.
- It should only care that "something can send notification".

## Bad design before DIP
```cpp
class EmailNotification {
public:
    void send() {
        cout << "Email sent" << endl;
    }
};

class OrderService {
private:
    EmailNotification email;
public:
    void placeOrder() {
        email.send();
    }
};
```

## What is wrong in this bad design
- `OrderService` directly depends on `EmailNotification`.
- If tomorrow you want SMS notification, you must change `OrderService`.
- If tomorrow you want push notification, again you must change `OrderService`.
- This makes the main business class less flexible.
- It also breaks extensibility and increases coupling.

## Good design after DIP
```cpp
class Notification {
public:
    virtual void send() = 0;
    virtual ~Notification() = default;
};

class EmailService : public Notification {
public:
    void send() override {
        cout << "Sending an Email as a Notification" << endl;
    }
};

class OrderService {
private:
    Notification* notification;
public:
    OrderService(Notification* n) {
        notification = n;
    }

    void placeOrder() {
        cout << "Order Placed Successfully" << endl;
        notification->send();
    }
};
```

## Why this design follows DIP
- `OrderService` depends on `Notification`, not on `EmailService`.
- `EmailService` is only one implementation of `Notification`.
- Later, you can add another class like `SMSService` without changing `OrderService`.
- So the business logic stays stable while the details can change.

## The main pattern to remember
Whenever you want to apply DIP, think in these 4 steps:

### Step 1: Find the high-level class
- Ask: which class contains the main logic?
- Example:
  - `OrderService`
  - `PaymentProcess`
  - `BookingService`

### Step 2: Find the changing detail
- Ask: which part may change in future?
- Example:
  - Email can become SMS
  - UPI can become Card
  - Wallet can be added later

### Step 3: Create an abstraction
- Make an abstract class or interface.
- Put only the common behavior there.
- Example:
  - `send()`
  - `pay(double amount)`

### Step 4: Inject the dependency
- Pass the object from outside.
- Usually this is done using the constructor.
- This is called **dependency injection**.

## Very important point: DIP and Dependency Injection are not the same
- DIP is a **design principle**.
- Dependency Injection is a **way to implement that principle**.

### Simple difference
- DIP says: depend on abstraction.
- Dependency Injection says: give the dependency from outside instead of creating it inside.

They are related, but they are not identical.

## File-by-file explanation

### `codingTask1.cpp`
- This file solves the order notification problem.
- The bad design is shown in comments at the top.
- Earlier, `OrderService` directly depended on an email class.

### Classes in this file
- `Notification`
  - Abstract base class
  - Has `send()`
- `EmailService`
  - Concrete class
  - Implements `send()`
- `OrderService`
  - High-level class
  - Depends on `Notification*`

### Flow of the code
1. Create an `EmailService` object.
2. Pass it into `OrderService`.
3. `OrderService` stores it as a `Notification*`.
4. When `placeOrder()` runs, it calls `notification->send()`.

### Important lesson from this file
- `OrderService` knows only one thing:
- "I need something that can send a notification."
- It does not care which exact notification class is used.

### `CodingTask2.cpp`
- This file applies the same idea to a payment system.

### Classes in this file
- `Payment`
  - Abstraction
  - Has `pay(double amount)`
- `PaymentProcess`
  - High-level class
  - Depends on `Payment*`
- `UPIPayment`
  - Concrete implementation
- `CardPayment`
  - Concrete implementation
- `WalletPayment`
  - Concrete implementation

### Why this is a very good DIP example
- Payment type can change anytime.
- Today you may use UPI.
- Tomorrow you may use card.
- Later you may use wallet.
- But `PaymentProcess` should not need modification every time.

### Flow of the code
1. Create one payment object.
2. Pass it to `PaymentProcess`.
3. Call `processPayment(amount)`.
4. `PaymentProcess` uses `payment->pay(amount)`.

### Main lesson from this file
- The process logic is separated from payment details.
- This makes the system open for extension and easier to maintain.

### `CodingTask3.cpp`
- This file is again a payment-based example, but for ticket booking.

### Classes in this file
- `Payment`
  - Same abstraction idea
- `BookingService`
  - High-level class
  - Depends on `Payment*`
- `UPIPayment`
- `CardPayment`
- `WalletPayment`

### Flow of the code
1. A payment method object is created.
2. That object is passed to `BookingService`.
3. `bookTicket(amount)` calls `payment->pay(amount)`.
4. After payment succeeds, ticket booking message is printed.

### Main lesson from this file
- Booking logic and payment logic are separate.
- This is exactly what DIP wants.

## How to write DIP code by yourself

### General template
```cpp
class Abstraction {
public:
    virtual void operation() = 0;
    virtual ~Abstraction() = default;
};

class ConcreteDetail : public Abstraction {
public:
    void operation() override {
        cout << "Concrete work" << endl;
    }
};

class HighLevelService {
private:
    Abstraction* dependency;
public:
    HighLevelService(Abstraction* d) {
        dependency = d;
    }

    void execute() {
        cout << "High-level logic running" << endl;
        dependency->operation();
    }
};
```

## How to write `main()` for DIP
This is the part that usually confuses people, so here is the simple rule:

### `main()` has 3 steps
1. Create the concrete object.
2. Pass it to the high-level class.
3. Call the business function.

### Example
```cpp
int main() {
    EmailService email;
    OrderService order(&email);
    order.placeOrder();
    return 0;
}
```

## Why `main()` is written like this
- `EmailService email;`
  - Creates the real object that knows how to send email.

- `OrderService order(&email);`
  - Passes that object into `OrderService`.
  - `OrderService` stores it as a `Notification*`.
  - This is dependency injection through constructor.

- `order.placeOrder();`
  - Runs the main business logic.
  - Internally it uses the abstraction to send the notification.

## Another `main()` example for payment
```cpp
int main() {
    Payment* p = new UPIPayment();
    PaymentProcess process(p);
    process.processPayment(1000);
    delete p;
    return 0;
}
```

## What is happening here
- `Payment* p = new UPIPayment();`
  - A `UPIPayment` object is created.
  - It is stored in a base class pointer `Payment*`.
  - This is runtime polymorphism.

- `PaymentProcess process(p);`
  - The high-level service receives a payment dependency.

- `process.processPayment(1000);`
  - The high-level service does not care whether the payment is UPI, card, or wallet.

## Easiest way to think about `main()`
- `main()` is the place where objects are connected.
- The service should not create its own dependency.
- `main()` creates the objects and passes them where needed.

So:
- business class does business work
- concrete class does detailed work
- `main()` wires them together

## If you want to change the behavior, what changes?
Only the object you create in `main()`.

### Example
```cpp
int main() {
    Payment* p = new CardPayment();
    PaymentProcess process(p);
    process.processPayment(1000);
    delete p;
    return 0;
}
```

- Here only the concrete dependency changed.
- `PaymentProcess` stays exactly the same.
- That is one of the biggest benefits of DIP.

## One more clean example
```cpp
class SMSService : public Notification {
public:
    void send() override {
        cout << "Sending SMS Notification" << endl;
    }
};

int main() {
    SMSService sms;
    OrderService order(&sms);
    order.placeOrder();
    return 0;
}
```

- No change inside `OrderService`.
- Only the dependency supplied from `main()` changed.

## Why virtual functions are used
- `virtual` allows runtime polymorphism.
- It means a base class pointer can call the correct derived class function.

Example:
```cpp
Payment* p = new WalletPayment();
p->pay(500);
```

- Even though `p` is of type `Payment*`, the `WalletPayment` version of `pay()` runs.

## Why virtual destructor is important
```cpp
virtual ~Payment() = default;
```

- This is important when deleting an object through a base class pointer.
- It helps ensure proper cleanup.
- It is a best practice for interface-like base classes.

## How to identify DIP violation in an interview or exam
Ask these questions:

### Question 1
- Is the main class directly creating or directly storing a concrete object?

### Question 2
- If one implementation changes, do I need to modify the business class?

### Question 3
- Can I add a new implementation without touching the main service class?

If the answers are:
- yes
- yes
- no

then there is a strong chance DIP is being violated.

## DIP vs OCP
- DIP says depend on abstraction.
- OCP says open for extension, closed for modification.
- DIP often helps achieve OCP.

### Example
- If `PaymentProcess` depends on `Payment`, then new payment types can be added.
- That means extension is easy.
- That also means existing business logic does not need modification.

## DIP vs ISP
- DIP is about **what you depend on**.
- ISP is about **not forcing unnecessary methods into one interface**.

### Simple difference
- DIP asks: "Are we depending on abstraction?"
- ISP asks: "Is this interface too large?"

## Common benefits of DIP
- Reduces tight coupling.
- Makes code easier to extend.
- Makes code easier to test.
- Makes code easier to maintain.
- Reuse becomes easier.
- Business logic becomes more stable.

## Why DIP helps in testing
- You can pass a fake or mock implementation.
- That means you can test the high-level class without using a real external service.

### Example idea
```cpp
class FakeNotification : public Notification {
public:
    void send() override {
        cout << "Fake notification for testing" << endl;
    }
};
```

- Now `OrderService` can be tested without a real email service.

## Common mistakes students make in DIP

### Mistake 1: Creating the dependency inside the service
```cpp
class OrderService {
private:
    EmailService email;
};
```

- This is not DIP-friendly because the service is tightly coupled.

### Mistake 2: Making abstraction but still depending on concrete class
```cpp
class OrderService {
private:
    EmailService* email;
};
```

- Still too tightly coupled.
- The member should be `Notification*`, not `EmailService*`.

### Mistake 3: Thinking DIP means "use inheritance everywhere"
- DIP is not about unnecessary inheritance.
- DIP is about correct dependency direction.
- In most simple C++ examples, abstraction is shown using inheritance and virtual functions.

### Mistake 4: Forgetting who should create the object
- The service should use the dependency.
- Usually `main()` should create and pass the dependency.

## Best revision trick
Remember this line:

**Do not make the service depend on a specific worker. Make it depend on a role.**

Examples:
- not email, but notification
- not UPI, but payment
- not card machine, but payment interface

## Quick checklist for writing DIP code
- Find the main business class.
- Find the part likely to change.
- Create an interface/abstract class for that part.
- Make concrete classes implement that interface.
- Store the dependency using base class pointer or reference.
- Pass the dependency from outside, usually in constructor.
- Call the function through the abstraction.

## Very short memory version
- High-level class = main logic
- Low-level class = detailed implementation
- Connect both using abstraction
- Pass dependency from outside

## Final understanding
- DIP does not remove dependencies.
- DIP improves **how dependencies are managed**.
- Your class will still depend on something.
- The goal is to depend on a stable abstraction, not on a changing detail.

## Summary
- `codingTask1.cpp` shows DIP with notifications.
- `CodingTask2.cpp` shows DIP with payment processing.
- `CodingTask3.cpp` shows DIP with ticket booking.
- In all three files, the main service depends on an abstraction.
- The concrete implementation is supplied from outside.
- `main()` is the place where objects are created and connected.

If you remember only one thing, remember this:

**A class should not directly depend on a specific implementation when it can depend on a common abstraction instead.**
