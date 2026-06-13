# Day 30 - LLD Interview Question Bank with Answers

This is the final revision file. Every question has an answer written below it. Theory questions have proper interview-style answers. Coding questions have the main class implementation.

---

# Topic 1: OOP (Top 15)

---

**Q: What is Object-Oriented Programming?**

OOP is a programming paradigm where the program is organized around objects rather than functions. An object bundles data (attributes) and behavior (methods) together. The four pillars are Encapsulation, Abstraction, Inheritance, and Polymorphism. In C++, every class you write is an object.

---

**Q: Difference between Class and Object?**

A class is a blueprint or template — it defines what attributes and methods an entity will have. An object is an actual instance created from that blueprint. For example, `Car` is a class. `myCar` created from it is an object. The class exists in code at compile time. The object exists in memory at runtime.

---

**Q: What is Encapsulation?**

Encapsulation means binding data and the methods that operate on that data together inside a class, and hiding the internal state from outside. You make member variables private and expose them only through public getters and setters. This way, the outside world cannot directly change internal state in an unexpected way. Example: a `BankAccount` class keeps `balance` private and only allows deposits through `deposit()`, which validates the amount first.

---

**Q: What is Abstraction?**

Abstraction means hiding the implementation details and only exposing what is necessary. A user of a class does not need to know how it works internally, only what it can do. In C++, abstraction is achieved using abstract classes and pure virtual functions. Example: `Payment` has `processPayment()` as a pure virtual function. The caller just calls it. Whether it calls Razorpay or Stripe internally is hidden.

---

**Q: What is Inheritance?**

Inheritance is when one class (child) derives properties and behavior from another class (parent). The child gets all public and protected members of the parent and can add its own or override existing ones. It models the IS-A relationship. Example: `CardPayment : public Payment` means CardPayment IS-A Payment.

---

**Q: What is Polymorphism?**

Polymorphism means "many forms". The same function call behaves differently depending on the actual object type at runtime. You can call `payment->processPayment()` and it will execute the right version — card, UPI, or wallet — based on what `payment` actually points to. This is the most powerful concept in OOP for writing extensible code.

---

**Q: Compile-time vs Runtime Polymorphism?**

Compile-time polymorphism is resolved by the compiler before the program runs. It is achieved through function overloading (same function name, different parameters) and templates. The compiler selects the correct version at compile time.

Runtime polymorphism is resolved during execution. It is achieved through virtual functions and inheritance. The correct function is selected at runtime based on the actual object type pointed to by a pointer or reference. Runtime polymorphism is what makes the Strategy Pattern and other OOP patterns work.

---

**Q: Virtual Function and why use it?**

A virtual function is a function declared in a base class with the `virtual` keyword. When called through a base class pointer, it calls the overridden version in the derived class. Without `virtual`, C++ calls the base class version regardless of what the pointer actually points to. You use virtual functions whenever you want runtime polymorphism — when the correct function to call should be determined at runtime, not compile time.

---

**Q: Pure Virtual Function?**

A pure virtual function is declared with `= 0` in the base class. It has no implementation in the base class. Any class that inherits from it must provide an implementation, or it too becomes abstract and cannot be instantiated. It forces subclasses to implement the function. Example: `virtual bool processPayment() = 0;` in the `Payment` class forces every payment type to define its own payment logic.

---

**Q: What is an Abstract Class?**

An abstract class is a class that has at least one pure virtual function. It cannot be instantiated directly. It exists only to be inherited from. Its purpose is to define a common interface that all subclasses must follow. Example: `Payment` is abstract. You cannot do `Payment p;` but you can do `Payment* p = new CardPayment(...);`.

---

**Q: Abstract Class vs Interface?**

In C++, there is no `interface` keyword. An abstract class with only pure virtual functions and no data members acts as an interface. The difference is: an abstract class can have some concrete methods and member variables, while an interface (in languages like Java) can have only method signatures. In C++, if a class has only pure virtual functions and no data, it is functionally equivalent to an interface.

---

**Q: What is Method Overloading?**

Method overloading means defining multiple functions with the same name but different parameter lists (different types or number of parameters). The compiler picks the right one at compile time. Example: `void add(int a, int b)` and `void add(double a, double b)` are overloaded. This is compile-time polymorphism.

---

**Q: What is Method Overriding?**

Method overriding means a child class provides its own implementation of a function that already exists in the parent class. The parent's version is marked `virtual`. The child's version is marked `override`. At runtime, if you call that function through a parent pointer pointing to a child object, the child's version runs. This is runtime polymorphism.

---

**Q: What is Dynamic Binding?**

Dynamic binding means the decision of which function to call is made at runtime, not compile time. When you call a virtual function through a base class pointer, the program looks up the actual type of the object and calls the correct overridden function. This is done through the vtable (virtual table) mechanism in C++. Dynamic binding is what makes polymorphism work.

---

**Q: What is the Diamond Problem?**

The diamond problem occurs in multiple inheritance when a class inherits from two classes that both inherit from the same base class. The derived class ends up with two copies of the base class, causing ambiguity. In C++, this is solved using virtual inheritance: `class B : virtual public A` and `class C : virtual public A`. This ensures only one shared copy of A exists. In practice, avoid multiple inheritance to avoid this problem entirely.

---

# Topic 2: SOLID Principles (Top 15)

---

**Q: Explain all SOLID principles.**

SOLID is a set of five design principles that make object-oriented code easier to maintain and extend.
- S: SRP — Single Responsibility Principle. One class, one job.
- O: OCP — Open/Closed Principle. Open for extension, closed for modification.
- L: LSP — Liskov Substitution Principle. Child classes must replace parent classes safely.
- I: ISP — Interface Segregation Principle. Interfaces should be small and focused.
- D: DIP — Dependency Inversion Principle. Depend on abstractions, not concrete types.

---

**Q: What is SRP?**

Single Responsibility Principle says a class should have only one reason to change. Each class should have one primary job. If a class handles booking, sends notifications, processes payments, and updates inventory all at once, it has too many responsibilities. Any small change in any one of those areas forces you to touch and risk breaking the whole class.

---

**Q: SRP violation example?**

A `Booking` class that also sends an email confirmation and charges the credit card violates SRP. Booking should only manage reservation data. The email belongs in `NotificationService`. The charge belongs in `PaymentService`. If the email provider changes, you should not have to edit the `Booking` class.

---

**Q: What is OCP?**

Open/Closed Principle says a class should be open for extension but closed for modification. You should be able to add new behavior by adding new code, not by editing existing code. Adding new code means adding new classes. Editing existing code means risking breaking things that already work.

---

**Q: How does Strategy Pattern support OCP?**

The Strategy Pattern allows you to add a new algorithm (a new strategy) by creating a new class that implements the strategy interface. The context class that uses it does not change at all. Example: `FareStrategy` has `NormalFare` and `SurgeFare`. To add `NightFare`, you create a new class. `RideService` never changes. This is OCP in action.

---

**Q: What is LSP?**

Liskov Substitution Principle says that wherever a parent class type is expected, you must be able to substitute a child class object without breaking the program. If you have a function that takes `Payment*` and processes it, passing `CardPayment*` or `UPIPayment*` must work correctly. If a subclass breaks the expected behavior of the parent, it violates LSP.

---

**Q: Real-world example of LSP violation?**

Classic example: `Bird` has a `fly()` method. `Penguin` extends `Bird` but cannot fly. If `Penguin` throws an exception in `fly()`, it violates LSP because any code that calls `bird->fly()` on a `Penguin*` will break. The fix: do not put `fly()` in `Bird`. Create a `FlyingBird` subclass for birds that can fly.

---

**Q: What is ISP?**

Interface Segregation Principle says clients should not be forced to implement interfaces they do not use. If an interface has 10 methods and a class only needs 2 of them, it should not be forced to implement all 10. Instead, break the interface into smaller, focused interfaces. Each class only implements what it actually needs.

---

**Q: Fat Interface problem?**

A fat interface has too many methods bundled together. If `IPayment` has `processPayment()`, `generateInvoice()`, `sendReceipt()`, and `handleRefund()` all in one interface, every class that implements it must provide all four methods, even if it only needs one. This creates unnecessary dependencies. The solution is to split it into `IPayable`, `IInvoiceable`, etc.

---

**Q: What is DIP?**

Dependency Inversion Principle says high-level modules should not depend on low-level modules. Both should depend on abstractions. In practice: `BookingService` should not hold a `CardPayment` object directly. It should hold a `Payment*` (an abstraction). The concrete type (`CardPayment`) is injected from outside. This makes it easy to swap the payment method without changing `BookingService`.

---

**Q: Why depend on abstractions?**

Because concrete types change. If `BookingService` directly uses `CardPayment`, and tomorrow you add UPI, you must edit `BookingService`. If it uses `Payment*` (an abstraction), adding UPI means creating `UPIPayment` and passing it in. `BookingService` never changes. The code is more stable, more testable, and easier to extend.

---

**Q: How does Dependency Injection help DIP?**

Dependency Injection means passing the dependency from outside instead of creating it inside. Instead of `BookingService` doing `Payment* p = new CardPayment()`, the caller creates `CardPayment` and passes it to `BookingService`. The service receives it as `Payment*`. This means `BookingService` never knows or cares which concrete payment type it uses.

---

**Q: Which SOLID principle is hardest to maintain?**

OCP is the hardest in practice because it requires predicting extension points upfront. You must know where the system is likely to change and design those areas with abstractions. If you add abstractions everywhere, the code becomes over-engineered. If you add them nowhere, every new feature requires editing existing code. Getting the balance right takes experience.

---

**Q: How do SOLID principles improve maintainability?**

SOLID reduces tight coupling and increases cohesion. Each class is small and focused (SRP), so you can change one part without affecting others. New features are added by extension, not by editing (OCP). Swapping implementations is safe (LSP). Dependencies are on interfaces, not concretes (DIP). The result is code that is easier to read, test, and change months after it was written.

---

**Q: Explain SOLID using one project you've designed.**

I can use the Movie Booking System. SRP: `Movie` stores data, `Seat` tracks availability, `BookingService` handles workflow — each class does one thing. OCP: adding a new payment method means adding a new class extending `Payment` — no existing class is touched. LSP: `CardPayment*` and `UPIPayment*` can both replace `Payment*` safely. ISP: `BookingService`, `PaymentService`, and `NotificationService` are separate — no class is forced to know about things it does not need. DIP: `BookingService` takes `Payment*` as a parameter — it never instantiates a concrete payment type.

---

# Topic 3: Singleton Pattern (Top 15)

---

**Q: What problem does Singleton solve?**

Singleton solves the problem of needing exactly one shared instance of a class across the entire application. Without it, different parts of the code could create multiple instances of the same class, leading to inconsistent state. For example, if two `Inventory` objects exist, one might say a product has 5 units and the other might say it has 3.

---

**Q: How is Singleton implemented?**

```cpp
class Inventory {
private:
    Inventory() {}  // private constructor

public:
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    static Inventory& getInstance() {
        static Inventory instance;  // created once, thread-safe in C++11
        return instance;
    }

    // actual methods
    void setStock(const string& id, int qty) { stock[id] = qty; }
    int getStock(const string& id) { return stock[id]; }

private:
    unordered_map<string, int> stock;
};
```

---

**Q: Why private constructor?**

The private constructor prevents anyone from calling `new Inventory()` or creating an `Inventory` on the stack directly. The only way to get the object is through `getInstance()`. This enforces that exactly one instance exists.

---

**Q: Why static instance?**

The static local variable inside `getInstance()` is created only once, on the first call to the function. Every subsequent call returns the same object. The static keyword ensures this. In C++11 and later, this initialization is guaranteed to be thread-safe.

---

**Q: Thread-safe Singleton?**

In C++11 and later, using a static local variable inside `getInstance()` is inherently thread-safe. The compiler guarantees that if two threads call `getInstance()` at the same time for the first time, only one will initialize the static variable. The other will wait. This is the simplest and recommended way in modern C++.

---

**Q: Lazy vs Eager Initialization?**

Lazy initialization: the instance is created only when `getInstance()` is first called. This is what the static local variable approach does. The object is not created if `getInstance()` is never called.

Eager initialization: the instance is created when the program starts, before any `getInstance()` call. This is done by initializing a static member variable at the class definition level. Eager initialization wastes memory if the instance is never used, but avoids any threading concern about first-time creation.

---

**Q: Double Checked Locking?**

Double checked locking is an older thread-safety technique used before C++11. You check if the instance is null, then lock a mutex, then check again, then create. It was needed because raw pointer-based Singletons were not thread-safe. In modern C++, just use a static local variable inside `getInstance()`. It is simpler, correct, and officially thread-safe.

---

**Q: Real-world examples?**

Logger (only one log file writer), Configuration Manager (settings loaded once from file), Database Connection Pool (one shared pool), Inventory Manager (one source of truth for stock).

---

**Q: Logger as Singleton?**

```cpp
class Logger {
private:
    Logger() {}
public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }
    void log(const string& message) {
        cout << "[LOG] " << message << "\n";
    }
};
// Usage: Logger::getInstance().log("Ride started");
```

---

**Q: Configuration Manager as Singleton?**

Same structure as Logger but it reads settings from a config file on first creation and stores them in a map. Every class that needs a config value calls `ConfigManager::getInstance().get("DB_URL")` instead of re-reading the file.

---

**Q: Inventory Manager as Singleton?**

The `Inventory` class in the E-Commerce system. It tracks stock for all products. If multiple instances existed, two separate orders could both read "1 unit remaining" and both succeed, making stock go to -1. The Singleton guarantees one shared stock source.

---

**Q: Singleton disadvantages?**

It is global state, which makes testing harder. You cannot easily replace the instance with a mock in unit tests. It can become a bottleneck if many threads access it simultaneously. It also couples callers to a specific class — they cannot use a different implementation without changing call sites.

---

**Q: Why Singleton can become an anti-pattern?**

When overused, Singleton becomes a way to pass global state around, which is the same problem global variables have. It makes code harder to test and harder to reason about because any part of the code can change the Singleton's state at any time. Use it only when a single shared instance is genuinely required, not just convenient.

---

**Q: How to test Singleton?**

One approach: provide a `reset()` method (for tests only) that clears the internal state. Another approach: use dependency injection — pass the Singleton by reference into constructors so tests can inject a fake or stub version. In practice, code that depends on a Singleton is harder to unit test than code that takes its dependencies via constructor parameters.

---

**Q: Where would you use Singleton in Parking Lot?**

The `ParkingLot` itself. There is exactly one physical parking lot. All entry and exit gates, all floors, and all spots belong to this one lot. Making it a Singleton ensures all parts of the system read from and write to the same lot state.

---

# Topic 4: Factory Pattern (Top 15)

---

**Q: What problem does Factory solve?**

Factory Pattern solves the problem of object creation when the exact type to create is not known at compile time, or when creation logic is complex. Without it, the caller does `new Sedan(...)` or `new SUV(...)` directly, creating a hard dependency. If you later rename or replace `Sedan`, every caller must be updated.

---

**Q: Factory vs Constructor?**

A constructor always creates the same type. A factory method can decide which subclass to create based on input. A constructor cannot be virtual or return a different type. A factory can take a string `"SEDAN"` and return a `Sedan*` typed as `Vehicle*`. This decouples the caller from the concrete type.

---

**Q: Factory vs Builder?**

Factory creates objects in a single step and is used when you have multiple types of a similar thing. Builder creates one complex object step by step when it has many optional parameters. Use Factory when you want `VehicleFactory::create("SEDAN")`. Use Builder when you want `UserBuilder().setName("Alice").setEmail("a@b.com").build()`.

---

**Q: Why not use if-else everywhere?**

Writing `if (type == "CARD") ... else if (type == "UPI")...` directly in the service class violates OCP. Every new type requires editing the service. The service also knows about every concrete class, creating tight coupling. A Factory centralizes creation in one place. Adding a new type means adding one case in the Factory and one new class — nothing else changes.

---

**Q: What is Factory Method?**

Factory Method is a design pattern where the base class defines a method for creating objects, but lets subclasses decide which class to instantiate. The creation is deferred to subclasses. Simple Factory (which most SDE-1 problems use) is not technically a design pattern — it is just a static method that takes a parameter and returns the right subclass. Both are acceptable at SDE-1 level.

---

**Q: Simple Factory vs Factory Method?**

Simple Factory: one static `create()` function with an if-else or switch. Straightforward but violates OCP because adding a type means editing the Factory.

Factory Method: an abstract `createProduct()` method in the base class, each subclass overrides it to create a specific type. More extensible but more complex. For SDE-1 interviews, Simple Factory is sufficient and expected.

---

**Q: Vehicle Factory example?**

```cpp
class VehicleFactory {
public:
    static Vehicle* createVehicle(const string& type, const string& id,
                                  const string& number) {
        if (type == "BIKE")  return new Bike(id, number);
        if (type == "SEDAN") return new Sedan(id, number);
        if (type == "SUV")   return new SUV(id, number);
        throw invalid_argument("Unknown type: " + type);
    }
};
```

---

**Q: Room Factory example?**

```cpp
class RoomFactory {
public:
    static Room* createRoom(const string& type, const string& id, double price) {
        if (type == "STANDARD") return new StandardRoom(id, price);
        if (type == "DELUXE")   return new DeluxeRoom(id, price);
        if (type == "SUITE")    return new SuiteRoom(id, price);
        throw invalid_argument("Unknown room type: " + type);
    }
};
```

---

**Q: Product Factory example?**

```cpp
class ProductFactory {
public:
    static Product* createProduct(const string& type, const string& id,
                                  const string& name, double price) {
        if (type == "ELECTRONICS") return new Electronics(id, name, price);
        if (type == "CLOTHING")    return new Clothing(id, name, price);
        if (type == "GROCERY")     return new Grocery(id, name, price);
        throw invalid_argument("Unknown product type: " + type);
    }
};
```

---

**Q: How Factory supports OCP?**

When you add a new product type, you create a new class and add one line in the Factory. The rest of the codebase — `OrderService`, `Cart`, `Order` — never changes. The Factory is the only class that knows about concrete types. Everything else only knows about the abstract base class.

---

**Q: When NOT to use Factory?**

When you only have one type and that will never change. When the creation logic is trivial. Over-engineering simple systems with Factory adds unnecessary complexity. Use it when you genuinely have multiple types or when the type needs to be determined at runtime.

---

**Q: Factory with polymorphism?**

Factory and polymorphism work together naturally. The Factory returns a base class pointer (`Vehicle*`, `Payment*`). The caller uses it through the base class interface. At runtime, the correct overridden method runs. This is the combination that makes your code extensible and loosely coupled.

---

**Q: Can Factory create Singleton objects?**

Yes. The Factory's `createPayment()` method could call `getInstance()` on a Singleton instead of using `new`. But typically, Factories create new instances. Singleton objects are fetched directly through `getInstance()`. Mixing both patterns is fine if it makes design sense.

---

**Q: Real-world use case?**

Any payment gateway integration. `PaymentFactory::create("RAZORPAY")` returns a `RazorpayPayment`. `PaymentFactory::create("STRIPE")` returns a `StripePayment`. The `OrderService` only calls `payment->processPayment()` and never knows which gateway was used.

---

**Q: Design a Payment Factory.**

```cpp
class PaymentFactory {
public:
    static Payment* createPayment(const string& type, const string& id,
                                  double amount, const string& detail) {
        if (type == "CARD")   return new CardPayment(id, amount, detail);
        if (type == "UPI")    return new UPIPayment(id, amount, detail);
        if (type == "WALLET") return new WalletPayment(id, amount, detail);
        throw invalid_argument("Unknown payment type: " + type);
    }
};
```

---

# Topic 5: Builder Pattern (Top 15)

---

**Q: Why Builder Pattern?**

When an object has many fields, some mandatory and many optional, constructors become unwieldy. Builder solves this by allowing the caller to set only the fields they care about, one at a time, in any order, before calling `build()` to get the final object.

---

**Q: Constructor Overloading problem?**

If you have a `User` with 8 fields and many are optional, you end up writing multiple constructors: `User(name)`, `User(name, email)`, `User(name, email, phone)` etc. This is called telescoping constructors. With 8 optional fields you could need dozens of combinations. It is unmanageable.

---

**Q: Telescoping Constructor problem?**

The telescoping constructor anti-pattern is when you create multiple constructors with increasing numbers of parameters to handle all optional combinations. The call site is also unclear: `new User("Alice", "", "9876543210", "", "bio")` — what does the empty string mean? Builder makes this readable and safe.

---

**Q: Fluent Interface?**

A fluent interface allows method chaining: `UserBuilder().setName("Alice").setEmail("a@b.com").setPhone("123").build()`. Each setter returns a reference to the builder itself, enabling the chain. The result reads like a sentence.

---

**Q: Why return `*this`?**

Each setter method in the Builder must return a reference to the builder (`Builder&`). Returning `*this` returns a reference to the current Builder object. This allows the next method call to be chained immediately on the same Builder. If you return by value, you create a copy and lose the previous state.

---

**Q: How Builder improves readability?**

Without Builder: `User u("Alice", "", "", "Bangalore", "Developer", "", "")` — seven parameters, unclear which is which.

With Builder: `UserBuilder().setName("Alice").setCity("Bangalore").setRole("Developer").build()` — every field is named at the call site. You only set what you need.

---

**Q: UserBuilder example?**

```cpp
class User {
public:
    string name, email, phone, city, bio;
};

class UserBuilder {
private:
    User user;
public:
    UserBuilder& setName(string name) { user.name = name; return *this; }
    UserBuilder& setEmail(string email) { user.email = email; return *this; }
    UserBuilder& setPhone(string phone) { user.phone = phone; return *this; }
    UserBuilder& setCity(string city) { user.city = city; return *this; }
    UserBuilder& setBio(string bio) { user.bio = bio; return *this; }
    User build() { return user; }
};

// Usage
User u = UserBuilder().setName("Alice").setEmail("a@b.com").setCity("Mumbai").build();
```

---

**Q: ComputerBuilder example?**

```cpp
class Computer {
public:
    string cpu, ram, storage, gpu;
};

class ComputerBuilder {
private:
    Computer comp;
public:
    ComputerBuilder& setCPU(string cpu) { comp.cpu = cpu; return *this; }
    ComputerBuilder& setRAM(string ram) { comp.ram = ram; return *this; }
    ComputerBuilder& setStorage(string s) { comp.storage = s; return *this; }
    ComputerBuilder& setGPU(string gpu) { comp.gpu = gpu; return *this; }
    Computer build() { return comp; }
};
```

---

**Q: Immutable objects with Builder?**

Make all fields private in the Product class and make `Builder` a friend class or a nested class. After `build()`, the object is returned with all fields set. The object has no setters — it cannot be changed after creation. This is how you achieve immutability with Builder.

---

**Q: Builder vs Factory?**

Factory creates one of many related types in a single step. Builder creates one complex object step by step with many optional parts. Use Factory when the question is "which type to create". Use Builder when the question is "how to configure this one type".

---

**Q: Builder vs Prototype?**

Prototype creates a copy of an existing object. Builder creates a new object from scratch by setting fields one at a time. Use Prototype when you want a copy of an existing configured object. Use Builder when you want to construct a fresh object with custom settings.

---

**Q: When should Builder be used?**

Use Builder when: an object has more than 4-5 parameters, many are optional, and the order of setting them should not matter. Also use it when readability of the creation call site matters more than brevity.

---

**Q: Advantages of Builder?**

Eliminates telescoping constructors, makes the creation code self-documenting, allows optional fields without passing nulls, and can enforce validation before `build()` is called.

---

**Q: Draw Builder UML.**

```
Director (optional)
    |
    v
Builder (abstract)
    |--- ConcreteBuilder
              |
              v
           Product
```

In practice (especially in C++), the Director is often skipped. The caller directly chains methods on the Builder.

---

**Q: Design a Laptop Builder.**

```cpp
class Laptop {
public:
    string brand, processor, ram, storage, gpu;
    int batteryHours;
};

class LaptopBuilder {
private:
    Laptop laptop;
public:
    LaptopBuilder& setBrand(string brand) { laptop.brand = brand; return *this; }
    LaptopBuilder& setProcessor(string p) { laptop.processor = p; return *this; }
    LaptopBuilder& setRAM(string ram) { laptop.ram = ram; return *this; }
    LaptopBuilder& setStorage(string s) { laptop.storage = s; return *this; }
    LaptopBuilder& setGPU(string gpu) { laptop.gpu = gpu; return *this; }
    LaptopBuilder& setBattery(int hrs) { laptop.batteryHours = hrs; return *this; }
    Laptop build() { return laptop; }
};

// Usage
Laptop l = LaptopBuilder()
              .setBrand("Dell")
              .setProcessor("i7")
              .setRAM("16GB")
              .setStorage("512GB SSD")
              .setBattery(8)
              .build();
```

---

# Topic 6: Adapter Pattern (Top 15)

---

**Q: What problem does Adapter solve?**

Adapter solves the incompatible interface problem. When you have a class (Adaptee) whose interface does not match what your code expects (Target), you create an Adapter in between that translates calls. It is the same idea as a power plug adapter — the plug shape changes, but the electricity flows through.

---

**Q: Target vs Adaptee?**

Target is the interface your code expects to work with. Adaptee is the existing class with an incompatible interface. Adapter implements the Target interface and internally uses the Adaptee to do the actual work.

---

**Q: Object Adapter vs Class Adapter?**

Object Adapter uses composition — it holds a reference to the Adaptee object. This is the preferred approach in C++ because it is more flexible.

Class Adapter uses multiple inheritance — the Adapter inherits from both Target and Adaptee. This works in C++ but is trickier and creates tight coupling. Prefer Object Adapter.

---

**Q: Real-world adapter examples?**

Integrating a new payment gateway when your code was written for Razorpay. Connecting to a legacy database when your new code expects a modern ORM interface. Reading from a third-party shipping API when your code expects a specific delivery interface.

---

**Q: Why use Adapter in Payment Gateway?**

Your `OrderService` depends on a `PaymentProcessor` interface with `processPayment(amount)`. Stripe's API looks completely different. You create `StripeAdapter` that implements `PaymentProcessor` and internally calls the Stripe SDK. `OrderService` never changes when you add Razorpay or PayPal — you just create new adapters.

---

**Q: Stripe + Razorpay integration?**

```cpp
// What your system expects
class PaymentProcessor {
public:
    virtual bool processPayment(double amount) = 0;
    virtual ~PaymentProcessor() = default;
};

// Stripe's existing API (Adaptee)
class StripeAPI {
public:
    bool chargeCard(double amount, string currency) {
        cout << "Stripe charging " << amount << " " << currency << "\n";
        return true;
    }
};

// Adapter
class StripeAdapter : public PaymentProcessor {
private:
    StripeAPI stripeApi;
public:
    bool processPayment(double amount) override {
        return stripeApi.chargeCard(amount, "INR");
    }
};

// Usage in OrderService: PaymentProcessor* p = new StripeAdapter();
// p->processPayment(500.0);
```

---

**Q: Adapter vs Facade?**

Adapter changes an interface to make it compatible with another. Facade simplifies a complex subsystem by providing a single, clean entry point. Adapter is about compatibility. Facade is about simplicity. They solve different problems.

---

**Q: Adapter vs Bridge?**

Adapter is used to make two existing incompatible interfaces work together (retrofitting). Bridge is a design decision made upfront to separate an abstraction from its implementation so both can vary independently. Adapter fixes incompatibility. Bridge prevents it.

---

**Q: Third-party API integration?**

Same pattern as payment. Your system defines a `IShippingService` interface. FedEx has a completely different API. You create `FedExAdapter` that implements `IShippingService` and internally calls the FedEx SDK. Your `OrderService` only talks to `IShippingService*` and works regardless of which shipping provider you use.

---

**Q: Legacy System integration?**

Your new code expects a `UserRepository` interface. The old database layer has a completely different method signature. You create `LegacyUserAdapter` that implements `UserRepository` and internally calls the old database methods. The new code works without modification.

---

**Q: Advantages of Adapter?**

Allows reuse of existing code without modifying it. Keeps client code clean (it only knows the Target interface). Makes it easy to swap third-party implementations.

---

**Q: Disadvantages of Adapter?**

Adds an extra layer of indirection, which can make debugging harder. If the Adaptee changes its interface, the Adapter must be updated. Too many Adapters can make the codebase hard to follow.

---

**Q: Can Adapter use composition?**

Yes, and it should. Object Adapter holds the Adaptee by reference or as a member variable (composition). This is more flexible than class-level inheritance because you can swap the Adaptee object at runtime.

---

**Q: How does Adapter support OCP?**

To add a new payment provider, you create a new Adapter class. The `OrderService` and the `PaymentProcessor` interface never change. This is OCP — the system is open for extension (new adapters) and closed for modification (no existing code changes).

---

**Q: Design a Payment Adapter.**

```cpp
class IPaymentGateway {
public:
    virtual bool pay(double amount) = 0;
    virtual ~IPaymentGateway() = default;
};

class RazorpaySDK {
public:
    bool executePayment(double amt, string currency) {
        cout << "Razorpay paying " << amt << " " << currency << "\n";
        return true;
    }
};

class RazorpayAdapter : public IPaymentGateway {
private:
    RazorpaySDK sdk;
public:
    bool pay(double amount) override {
        return sdk.executePayment(amount, "INR");
    }
};
```

---

# Topic 7: Strategy Pattern (Top 15)

---

**Q: What problem does Strategy solve?**

Strategy solves the problem of selecting an algorithm at runtime without hard-coding it. When a class needs to do a task in multiple different ways, and the way is chosen at runtime, Strategy extracts each way into a separate class. The context class holds a reference to the strategy and calls it. Changing the algorithm means changing the strategy object, not editing the context class.

---

**Q: Strategy vs Inheritance?**

Inheritance for algorithms means creating a subclass for each variation. This works but creates a deep hierarchy and cannot change behavior at runtime without creating new objects. Strategy uses composition — the algorithm is an object injected into the context. You can swap algorithms at runtime by simply assigning a different strategy object.

---

**Q: Why not use if-else?**

If-else for algorithm selection works but violates OCP. Every new algorithm requires editing the if-else block. The class that contains the if-else knows about every algorithm. Strategy moves each algorithm into its own class. Adding a new one means creating a new class, not editing the existing if-else.

---

**Q: How does Strategy support OCP?**

Each algorithm is in its own class. Adding a new algorithm (NightFare, PercentageSplit) means creating a new class that extends the strategy interface. The context class (Ride, Expense) and everything that uses it never changes.

---

**Q: Expense Split Strategy?**

```cpp
class SplitStrategy {
public:
    virtual double calculate(double total, int participants) = 0;
    virtual ~SplitStrategy() = default;
};

class EqualSplit : public SplitStrategy {
public:
    double calculate(double total, int n) override { return total / n; }
};

class PercentageSplit : public SplitStrategy {
private:
    double pct;
public:
    PercentageSplit(double pct) : pct(pct) {}
    double calculate(double total, int) override { return total * pct / 100.0; }
};
```

---

**Q: Fare Strategy?**

```cpp
class FareStrategy {
public:
    virtual double calculateFare(double km, VehicleType type) = 0;
    virtual ~FareStrategy() = default;
};

class NormalFare : public FareStrategy {
public:
    double calculateFare(double km, VehicleType type) override {
        return baseRate(type) * km;
    }
};

class SurgeFare : public FareStrategy {
public:
    double calculateFare(double km, VehicleType type) override {
        return baseRate(type) * km * 1.5;
    }
};
```

---

**Q: Pricing Strategy?**

```cpp
class PricingStrategy {
public:
    virtual double calculatePrice(double basePrice) = 0;
    virtual ~PricingStrategy() = default;
};

class NormalPricing : public PricingStrategy {
public:
    double calculatePrice(double base) override { return base; }
};

class WeekendPricing : public PricingStrategy {
public:
    double calculatePrice(double base) override { return base * 1.2; }
};

class HolidayPricing : public PricingStrategy {
public:
    double calculatePrice(double base) override { return base * 1.5; }
};
```

---

**Q: Payment Strategy?**

The `Payment` class hierarchy in every system we built is Strategy Pattern. `Payment` is the strategy interface. `CardPayment`, `UPIPayment`, `WalletPayment` are concrete strategies. `BookingService` or `OrderService` holds a `Payment*` and calls `processPayment()` without knowing which type it is.

---

**Q: Strategy vs State Pattern?**

Both use an object to represent a behavior. The difference is intent. Strategy is for selecting between different algorithms that do the same job differently (fare calculation). State is for objects whose behavior changes based on their internal state (Ride: REQUESTED behaves differently from COMPLETED). In Strategy, the algorithm is swapped from outside. In State, the object itself transitions between states.

---

**Q: How are strategies selected?**

Typically at object creation time or before calling the relevant method. The caller decides which strategy to use based on business logic (is it peak hours? use SurgeFare. is it a percentage split? use PercentageSplit). The strategy object is passed to the context via constructor or a setter method.

---

**Q: Real-world examples?**

Sorting algorithms (QuickSort vs MergeSort selectable at runtime), compression algorithms (ZIP vs RAR), payment methods (Card vs UPI vs Wallet), fare calculation (Normal vs Surge vs Night), expense splitting (Equal vs Exact vs Percentage).

---

**Q: Advantages?**

Open/Closed: new algorithms without editing context. Eliminates if-else chains. Algorithms can be reused across different contexts. Easy to test each algorithm in isolation.

---

**Q: Disadvantages?**

The caller must know which strategy to choose. If there are only two strategies and they will never change, using Strategy adds complexity without benefit. Strategy objects can sometimes increase object count.

---

**Q: Design Discount Strategy.**

```cpp
class DiscountStrategy {
public:
    virtual double applyDiscount(double price) = 0;
    virtual ~DiscountStrategy() = default;
};

class NoDiscount : public DiscountStrategy {
public:
    double applyDiscount(double price) override { return price; }
};

class PercentageDiscount : public DiscountStrategy {
private:
    double pct;
public:
    PercentageDiscount(double pct) : pct(pct) {}
    double applyDiscount(double price) override { return price * (1.0 - pct / 100.0); }
};

class FlatDiscount : public DiscountStrategy {
private:
    double flat;
public:
    FlatDiscount(double flat) : flat(flat) {}
    double applyDiscount(double price) override { return max(0.0, price - flat); }
};
```

---

**Q: Explain Strategy using Splitwise.**

In Splitwise, when you add an expense, you choose how to split it. If you choose Equal, everyone pays the same. If you choose Exact, each person pays a specific amount. If you choose Percentage, each person pays a portion of the total.

Rather than writing `if (splitType == "EQUAL") ... else if ...` inside the `Expense` class, I define a `Split` abstract class with a `calculateSplit()` method. `EqualSplit`, `ExactSplit`, and `PercentageSplit` each implement it. The `Expense` holds a list of `Split*` objects. When `calculateSplits()` is called, each split calculates its own amount. Adding PercentageSplit never requires touching `Expense` or `ExpenseService`.

---

# Topic 8: Relationship Questions (Top 15)

---

**Q: Association vs Aggregation?**

Association: two objects know about each other. Neither owns the other. `Customer ↔ Order` — the Customer knows their Orders, the Order knows its Customer. Neither is responsible for the other's lifetime.

Aggregation: a weaker form of ownership. The parent holds a reference to the child, but the child can exist without the parent. `Hotel → Reservations`: if the Hotel object is destroyed, the Reservation records still exist (in the database).

---

**Q: Aggregation vs Composition?**

Aggregation: parent holds a reference but does not own the child. Child can exist without the parent. Example: `Driver → Vehicle`. If the Driver object is deleted, the Vehicle record still exists.

Composition: parent owns the child. Child cannot exist without the parent. If the parent is destroyed, the child is also destroyed. Example: `Screen → Seats`. If a Screen is destroyed, its Seats have no purpose and are also destroyed.

---

**Q: Composition vs Inheritance?**

Composition: HAS-A relationship. A class contains an object of another class as a member. `BookingService has-a PaymentService`. The composed object can be swapped at runtime.

Inheritance: IS-A relationship. A class extends another and gets all its properties. `CardPayment is-a Payment`. Cannot be changed at runtime.

Prefer composition over inheritance when possible. Inheritance is appropriate only for genuine IS-A relationships.

---

**Q: IS-A vs HAS-A?**

IS-A is tested by asking: "Is X really a type of Y in all situations?" If yes, use inheritance. `Sedan is-a Vehicle` — yes, always.

HAS-A is tested by asking: "Does X contain or use Y?" If yes, use composition or aggregation. `BookingService has-a NotificationService` — BookingService uses NotificationService, it is not a type of it.

---

**Q: Parent dies, child survives?**

This is Aggregation. The child has an independent lifecycle. Example: `Group → Users`. If the Group object is deleted, the Users continue to exist. The Group held references to Users, not ownership.

---

**Q: Parent dies, child dies?**

This is Composition. The child's lifecycle is tied to the parent. Example: `Screen → Seats`. Seats are created with the Screen and destroyed with it. A Seat outside a Screen has no meaning. In C++, the parent's destructor deletes the child objects.

---

**Q: Customer ↔ Order relationship?**

Association. A Customer places many Orders. An Order belongs to one Customer. Neither owns the other. If the Customer object is destroyed in memory, the Order records still exist in the database. They simply reference each other through IDs.

---

**Q: Library ↔ Book relationship?**

Aggregation. A Library contains Books, but Books can exist outside the Library context (a book can be in multiple libraries, or in no library at all). The Library holds references to Books but does not own their lifecycle.

---

**Q: Hotel ↔ Room relationship?**

Composition. Rooms are part of the Hotel. A Room without a Hotel has no meaning. If the Hotel is destroyed, its Rooms are destroyed with it. In C++, the Hotel's destructor should delete the Room objects.

---

**Q: Theater ↔ Screen relationship?**

Composition. A Screen belongs to exactly one Theater. If the Theater object is destroyed, its Screens go with it. Seats inside Screens are also Composition — Seats die with Screens.

---

**Q: Bank ↔ Account relationship?**

Aggregation. An Account can exist independently in the database. The Bank holds references to Accounts but deleting a Bank object does not mean the Account records are gone. Accounts outlive the Bank object in memory.

---

**Q: Driver ↔ Vehicle relationship?**

Aggregation. A Driver uses a Vehicle but does not own its lifecycle. The Vehicle can be reassigned to another driver. If the Driver object is removed from the system, the Vehicle record still exists.

---

**Q: Group ↔ User relationship?**

Aggregation. Users can belong to multiple groups and can exist without any group. The Group holds references to Users. Removing a Group does not delete the User records.

---

**Q: When to use inheritance?**

Use inheritance when there is a genuine IS-A relationship that holds true in every context. Use it when subclasses share behavior that should be defined once in the parent. Use it when polymorphism is needed — calling different implementations through a common base pointer.

---

**Q: When NOT to use inheritance?**

Do not use inheritance just to reuse code. Do not use it for a HAS-A relationship. Do not create deep inheritance hierarchies — they become hard to understand and maintain. If you find yourself using inheritance only to get some utility methods, use composition instead. Prefer composition over inheritance when in doubt.

---

# Topic 9: LLD Interview Process (Top 15)

---

**Q: How do you start an LLD interview?**

I start by repeating the problem statement to confirm I understood it correctly. Then I ask 3 to 5 clarifying questions about features, constraints, and edge cases. After getting answers, I announce the entities I have identified. I then describe the relationships between them, identify the core business object, and define its states. Then I discuss design patterns. Finally I write the main class code.

---

**Q: How do you gather requirements?**

Ask about what the system should support. Ask about actors (who uses it). Ask about edge cases (what happens if payment fails? can a user cancel?). Ask about constraints (how many users, what happens under load?). Confirm your understanding before designing. Interviewers expect you to gather requirements — it shows maturity.

---

**Q: How do you identify entities?**

Use the five-category framework: Actors (who uses the system), Business Objects (core things being managed), Records (history to store), Containers (things that hold other things), Services (things that perform actions). Every noun in the problem description is a candidate entity.

---

**Q: How do you identify responsibilities?**

For each entity, ask: why does this object exist? The answer is its responsibility. Keep it narrow. If the answer contains "and also", split it into two classes. The responsibility is the SRP test.

---

**Q: How do you identify relationships?**

Apply the four questions: IS-A? (Inheritance). Parent dies, child dies? (Composition). Parent dies, child survives? (Aggregation). They just know each other? (Association). Go through every pair of classes and classify.

---

**Q: What is a Core Business Object?**

The Core Business Object is the class that represents the actual business transaction in the system. It connects all the main actors and entities, holds the status enum, and drives the workflow. In Movie Booking it is `Booking`. In Cab Booking it is `Ride`. In E-Commerce it is `Order`. Focus your design around this class.

---

**Q: How do you identify design patterns?**

Ask trigger questions: Multiple algorithms for the same task? Strategy. Need to create different object types dynamically? Factory. Only one instance allowed? Singleton. Many optional fields? Builder. Wrapping a third-party API? Adapter. These five cover 95% of SDE-1 LLD interviews.

---

**Q: How do you identify states?**

Look at the Core Business Object. Ask: what are the stages this transaction goes through from creation to completion? What can go wrong and cause a different path? Draw the state transitions. Implement them as an `enum class`. Add state-transition methods that validate the current state before changing it.

---

**Q: How do you structure your answer?**

Requirements first (2 minutes). Entities and relationships (3 minutes). Core Business Object and states (2 minutes). Design patterns (2 minutes). Write main class and key methods (5-8 minutes). SOLID review at the end (1 minute). Total: under 20 minutes for SDE-1.

---

**Q: What if requirements change?**

Say: "That is a good point. Let me see how this affects the design." Show that your design is extensible. If you followed OCP, adding a new feature means a new class, not editing existing ones. If it requires a structural change, acknowledge it and propose the minimal change needed. Never act flustered — requirement changes are a normal part of the interview.

---

**Q: What if interviewer adds a new feature?**

This is a test of your OCP compliance. If you used Strategy Pattern for payment, adding a new payment method is just a new class. If you defined states with an enum, adding a new state is adding one enum value and handling it in the relevant method. Show how your design accommodates the change cleanly.

---

**Q: How do you ensure extensibility?**

Use abstractions (interfaces / abstract classes) at the boundaries where you expect change. Use Strategy Pattern for algorithms. Use Factory for object creation. Depend on abstractions via dependency injection. Define enum states clearly so new states can be added. Avoid hard-coding type-specific logic inside service classes.

---

**Q: How do you apply SOLID?**

SRP: keep classes small and focused. OCP: use Strategy and Factory at extension points. LSP: ensure subclasses do not break parent expectations. ISP: keep interfaces small; split large ones. DIP: pass dependencies through constructors as abstract types. Run through each principle at the end of your design as a checklist.

---

**Q: How do you approach an unknown problem?**

Apply the 8-step framework. If you do not know the domain well, ask more clarifying questions. Then identify the actors, the core things being managed, and the main transaction. Find the core business object. Define its states. Apply patterns where triggered. You do not need to know the business domain — you need the design process. The framework applies to any system.

---

**Q: Walk me through your design process.**

I start by clarifying requirements so I know exactly what to design. Then I identify entities using the five-category framework: Actors, Business Objects, Records, Containers, Services. I assign a single responsibility to each entity. Then I classify relationships using IS-A, composition, aggregation, and association tests. I find the core business object — the class that represents the main transaction — and define its states as an enum. I then look for design pattern triggers and apply Strategy, Factory, Singleton, Builder, or Adapter as needed. I write the core classes with proper encapsulation. Finally I verify against SOLID principles before presenting the design.

---

# Topic 10: System Design Problems (Top 15)

For these, the answer for each is the key design decision and the core classes to mention. The full code is in the respective day folders.

---

**Q: Design Parking Lot.**

Core object: Ticket. Entities: ParkingLot, ParkingFloor, ParkingSpot, Vehicle, Ticket, FeeCalculator. Patterns: Strategy (fee calculation — hourly, flat), Singleton (ParkingLot). Key states: Spot AVAILABLE / OCCUPIED. Key relationship: ParkingLot → ParkingFloor (aggregation), ParkingFloor → ParkingSpot (composition).

---

**Q: Design ATM.**

Core object: Transaction. Entities: ATM, Card, Account, Transaction, CashDispenser. Patterns: State Pattern (ATM states: Idle, CardInserted, PINEntered, Authenticated). Key flow: Insert card → Enter PIN → Select operation → Dispense cash or show balance.

---

**Q: Design Movie Booking System.**

Core object: Booking. Entities: Movie, Theater, Screen, Show, Seat, Customer, Booking, Ticket, Payment. Patterns: Strategy (payment), Factory (payment objects). Key states: Booking PENDING / CONFIRMED / CANCELLED. Key relationships: Screen → Seats (composition), Show knows Movie and Screen (association).

---

**Q: Design Hotel Management System.**

Core object: Reservation. Entities: Hotel, Room, Guest, Reservation, Payment, Invoice. Patterns: Strategy (pricing — normal, weekend, holiday), Factory (room types). Key states: Reservation CREATED / CONFIRMED / CHECKED_IN / CHECKED_OUT / CANCELLED. Key relationship: Hotel → Rooms (composition).

---

**Q: Design Cab Booking System.**

Core object: Ride. Entities: User, Driver, Vehicle, Ride, Payment. Patterns: Strategy (fare — normal, surge, night), Factory (vehicle types). Key states: Ride REQUESTED / ACCEPTED / IN_PROGRESS / COMPLETED / CANCELLED. Key relationship: Driver → Vehicle (aggregation).

---

**Q: Design Splitwise.**

Core object: Expense. Entities: User, Group, Expense, Split, BalanceSheet, ExpenseService. Patterns: Strategy (split type — equal, exact, percentage). Key algorithm: BalanceSheet update after each expense. Key relationship: Group → Users and Expenses (aggregation), Expense → Splits (composition).

---

**Q: Design E-Commerce Platform.**

Core object: Order. Entities: Customer, Product, Cart, Order, Inventory, Payment. Patterns: Strategy (payment), Singleton (Inventory), Factory (product types). Key states: Order PLACED / PAYMENT_CONFIRMED / SHIPPED / DELIVERED / CANCELLED. Key feature: stock check and restoration on cancel.

---

**Q: Design Food Delivery System.**

Core object: Order. Entities: Customer, Restaurant, MenuItem, Cart, Order, DeliveryAgent, Payment. Patterns: Strategy (payment), Factory (order types). Key states: Order PLACED / ACCEPTED / PREPARING / PICKED_UP / DELIVERED / CANCELLED. Key feature: restaurant can reject order.

---

**Q: Design Library Management System.**

Core object: BookLoan. Entities: Library, Book, Member, BookLoan, Fine. Patterns: Singleton (Library). Key states: Loan ACTIVE / RETURNED / OVERDUE. Key feature: fine calculation based on overdue days (Strategy Pattern for fine rules).

---

**Q: Design Elevator System.**

Core object: ElevatorRequest. Entities: Building, Elevator, ElevatorRequest, ElevatorController. Patterns: Strategy (scheduling algorithm — nearest elevator, round robin), State Pattern (elevator state: IDLE, MOVING_UP, MOVING_DOWN). Key feature: dispatching the right elevator for a floor request.

---

**Q: Design Vending Machine.**

Core object: Transaction. Entities: VendingMachine, Product, Inventory, Coin, Transaction. Patterns: State Pattern (machine states: IDLE, PRODUCT_SELECTED, PAYMENT_PENDING, DISPENSING). Key feature: exact change handling and refund.

---

**Q: Design Meeting Scheduler.**

Core object: Meeting. Entities: User, Calendar, Room, MeetingRequest, Meeting. Patterns: Strategy (conflict resolution). Key feature: check room and participant availability before scheduling. Key states: Meeting REQUESTED / CONFIRMED / CANCELLED.

---

**Q: Design Chess Game.**

Core object: Move. Entities: Board, Piece, Player, Move, GameController. Patterns: Factory (piece creation — King, Queen, Rook, Bishop, Knight, Pawn). Key feature: move validation per piece type (polymorphism — each Piece has `isValidMove()`).

---

**Q: Design Car Rental System.**

Core object: Reservation. Entities: Car, Customer, Reservation, Payment, Invoice. Patterns: Strategy (pricing — daily, weekly, long-term), Factory (car types). Key states: Reservation PENDING / CONFIRMED / ACTIVE / COMPLETED / CANCELLED. Key feature: car availability check before booking.

---

**Q: Design Online Auction System.**

Core object: Bid. Entities: Auction, Item, Bidder, Bid, AuctionResult. Patterns: Observer Pattern (notify all bidders when a new highest bid is placed). Key feature: bid validation (new bid must exceed current highest bid), auction closing at deadline.

---

# Coding Questions — Main Class Implementations

---

**Q: Implement Singleton.**

```cpp
class Singleton {
private:
    Singleton() {}
public:
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    static Singleton& getInstance() {
        static Singleton instance;
        return instance;
    }
    void doWork() { cout << "Singleton working\n"; }
};
```

---

**Q: Implement Factory Pattern.**

```cpp
class Animal {
public:
    virtual void speak() = 0;
    virtual ~Animal() = default;
};
class Dog : public Animal { public: void speak() override { cout << "Woof\n"; } };
class Cat : public Animal { public: void speak() override { cout << "Meow\n"; } };

class AnimalFactory {
public:
    static Animal* create(const string& type) {
        if (type == "DOG") return new Dog();
        if (type == "CAT") return new Cat();
        throw invalid_argument("Unknown: " + type);
    }
};
```

---

**Q: Implement Builder Pattern.**

```cpp
class Pizza {
public:
    string size, crust;
    bool cheese = false, pepperoni = false;
};

class PizzaBuilder {
private:
    Pizza pizza;
public:
    PizzaBuilder& setSize(string s) { pizza.size = s; return *this; }
    PizzaBuilder& setCrust(string c) { pizza.crust = c; return *this; }
    PizzaBuilder& addCheese() { pizza.cheese = true; return *this; }
    PizzaBuilder& addPepperoni() { pizza.pepperoni = true; return *this; }
    Pizza build() { return pizza; }
};

// Usage: Pizza p = PizzaBuilder().setSize("Large").addCheese().build();
```

---

**Q: Implement Strategy Pattern.**

```cpp
class SortStrategy {
public:
    virtual void sort(vector<int>& data) = 0;
    virtual ~SortStrategy() = default;
};

class BubbleSort : public SortStrategy {
public:
    void sort(vector<int>& data) override {
        // bubble sort logic
        cout << "Bubble sorting\n";
    }
};

class QuickSort : public SortStrategy {
public:
    void sort(vector<int>& data) override {
        cout << "Quick sorting\n";
    }
};

class Sorter {
private:
    SortStrategy* strategy;
public:
    Sorter(SortStrategy* s) : strategy(s) {}
    void setStrategy(SortStrategy* s) { strategy = s; }
    void sort(vector<int>& data) { strategy->sort(data); }
};
```

---

**Q: Implement Adapter Pattern.**

```cpp
class IPayment {
public:
    virtual bool pay(double amount) = 0;
    virtual ~IPayment() = default;
};

class StripeSDK {
public:
    bool chargeCard(double amt, string currency) {
        cout << "Stripe: charging " << amt << " " << currency << "\n";
        return true;
    }
};

class StripeAdapter : public IPayment {
private:
    StripeSDK stripe;
public:
    bool pay(double amount) override {
        return stripe.chargeCard(amount, "INR");
    }
};
```

---

**Q: ParkingSpot class.**

```cpp
class ParkingSpot {
private:
    string spotId;
    VehicleType spotType;
    Vehicle* parkedVehicle;

public:
    ParkingSpot(string id, VehicleType type)
        : spotId(id), spotType(type), parkedVehicle(nullptr) {}

    bool isAvailable() const { return parkedVehicle == nullptr; }
    bool canPark(const Vehicle* v) const {
        return isAvailable() && spotType == v->getType();
    }
    bool parkVehicle(Vehicle* v) {
        if (!canPark(v)) return false;
        parkedVehicle = v;
        return true;
    }
    void removeVehicle() { parkedVehicle = nullptr; }
    string getSpotId() const { return spotId; }
};
```

---

**Q: Ticket class.**

```cpp
class Ticket {
private:
    string ticketId;
    Vehicle* vehicle;
    ParkingSpot* spot;
    time_t entryTime;

public:
    Ticket(string id, Vehicle* v, ParkingSpot* s)
        : ticketId(id), vehicle(v), spot(s), entryTime(time(nullptr)) {}

    string getTicketId() const { return ticketId; }
    Vehicle* getVehicle() const { return vehicle; }
    ParkingSpot* getSpot() const { return spot; }
    time_t getEntryTime() const { return entryTime; }
};
```

---

**Q: FeeCalculator using Strategy.**

```cpp
class FeeStrategy {
public:
    virtual double calculateFee(double hours, VehicleType type) = 0;
    virtual ~FeeStrategy() = default;
};

class HourlyFee : public FeeStrategy {
public:
    double calculateFee(double hours, VehicleType type) override {
        double rate = (type == VehicleType::BIKE) ? 10 :
                      (type == VehicleType::CAR)  ? 20 : 30;
        return rate * hours;
    }
};

class FeeCalculator {
private:
    FeeStrategy* strategy;
public:
    FeeCalculator(FeeStrategy* s) : strategy(s) {}
    double calculate(double hours, VehicleType type) {
        return strategy->calculateFee(hours, type);
    }
};
```

---

**Q: Ride class with RideStatus.**

```cpp
enum class RideStatus { REQUESTED, ACCEPTED, IN_PROGRESS, COMPLETED, CANCELLED };

class Ride {
private:
    string rideId;
    User* user;
    Driver* driver;
    string source, destination;
    double distanceKm, fare;
    RideStatus status;
    FareStrategy* fareStrategy;

public:
    Ride(string id, User* u, string src, string dst,
         double dist, FareStrategy* fs)
        : rideId(id), user(u), driver(nullptr), source(src),
          destination(dst), distanceKm(dist), fare(0), 
          status(RideStatus::REQUESTED), fareStrategy(fs) {}

    void assignDriver(Driver* d) { driver = d; status = RideStatus::ACCEPTED; }
    void startRide()    { status = RideStatus::IN_PROGRESS; }
    void completeRide() {
        fare = fareStrategy->calculateFare(distanceKm, driver->getVehicle()->getVehicleType());
        status = RideStatus::COMPLETED;
    }
    void cancelRide()   { status = RideStatus::CANCELLED; }

    RideStatus getStatus() const { return status; }
    double getFare() const { return fare; }
};
```

---

**Q: Expense class using SplitStrategy.**

```cpp
class Split {
protected:
    User* user;
    double splitAmount;
public:
    Split(User* u) : user(u), splitAmount(0) {}
    virtual void calculateSplit(double total, int n) = 0;
    User* getUser() const { return user; }
    double getSplitAmount() const { return splitAmount; }
    virtual ~Split() = default;
};

class Expense {
private:
    string expenseId;
    double totalAmount;
    User* paidBy;
    vector<Split*> splits;

public:
    Expense(string id, double amt, User* paidBy)
        : expenseId(id), totalAmount(amt), paidBy(paidBy) {}

    ~Expense() { for (auto s : splits) delete s; }

    void addSplit(Split* s) { splits.push_back(s); }
    void calculateSplits() {
        int n = splits.size();
        for (auto s : splits) s->calculateSplit(totalAmount, n);
    }
    User* getPaidBy() const { return paidBy; }
    const vector<Split*>& getSplits() const { return splits; }
};
```

---

**Q: Reservation class.**

```cpp
enum class ReservationStatus { PENDING, CONFIRMED, CHECKED_IN, CHECKED_OUT, CANCELLED };

class Reservation {
private:
    string reservationId;
    Guest* guest;
    Room* room;
    string checkInDate, checkOutDate;
    ReservationStatus status;

public:
    Reservation(string id, Guest* g, Room* r, string in, string out)
        : reservationId(id), guest(g), room(r),
          checkInDate(in), checkOutDate(out), status(ReservationStatus::PENDING) {}

    void confirm()   { status = ReservationStatus::CONFIRMED; }
    void checkIn()   { status = ReservationStatus::CHECKED_IN; }
    void checkOut()  { status = ReservationStatus::CHECKED_OUT; }
    void cancel() {
        status = ReservationStatus::CANCELLED;
        room->release();
    }

    string getReservationId() const { return reservationId; }
    ReservationStatus getStatus() const { return status; }
};
```

---

**Q: Booking class.**

```cpp
enum class BookingStatus { PENDING, CONFIRMED, CANCELLED };

class Booking {
private:
    string bookingId;
    Customer* customer;
    Show* show;
    vector<Seat*> bookedSeats;
    BookingStatus status;
    double totalAmount;

public:
    Booking(string id, Customer* c, Show* s, vector<Seat*> seats)
        : bookingId(id), customer(c), show(s),
          bookedSeats(seats), status(BookingStatus::PENDING), totalAmount(0) {
        for (auto seat : seats) totalAmount += seat->getPrice();
    }

    void confirm() { status = BookingStatus::CONFIRMED; }
    void cancel() {
        status = BookingStatus::CANCELLED;
        for (auto seat : bookedSeats) seat->release();
    }

    string getBookingId() const { return bookingId; }
    double getTotalAmount() const { return totalAmount; }
    BookingStatus getStatus() const { return status; }
};
```

---

**Q: Payment hierarchy.**

```cpp
class Payment {
protected:
    string paymentId;
    double amount;
    bool paid;
public:
    Payment(string id, double amt) : paymentId(id), amount(amt), paid(false) {}
    virtual bool processPayment() = 0;
    bool isPaid() const { return paid; }
    virtual ~Payment() = default;
};

class CardPayment : public Payment {
    string cardNumber;
public:
    CardPayment(string id, double amt, string card)
        : Payment(id, amt), cardNumber(card) {}
    bool processPayment() override {
        cout << "Card payment of Rs." << amount << " processed\n";
        paid = true;
        return true;
    }
};

class UPIPayment : public Payment {
    string upiId;
public:
    UPIPayment(string id, double amt, string upi)
        : Payment(id, amt), upiId(upi) {}
    bool processPayment() override {
        cout << "UPI payment of Rs." << amount << " to " << upiId << "\n";
        paid = true;
        return true;
    }
};
```

---

**Q: Inventory Manager Singleton.**

```cpp
class InventoryManager {
private:
    InventoryManager() {}
    unordered_map<string, int> stock;

public:
    InventoryManager(const InventoryManager&) = delete;
    InventoryManager& operator=(const InventoryManager&) = delete;

    static InventoryManager& getInstance() {
        static InventoryManager instance;
        return instance;
    }

    void setStock(const string& id, int qty) { stock[id] = qty; }
    int getStock(const string& id) const {
        auto it = stock.find(id);
        return it != stock.end() ? it->second : 0;
    }
    bool reduceStock(const string& id, int qty) {
        if (getStock(id) < qty) return false;
        stock[id] -= qty;
        return true;
    }
    void restoreStock(const string& id, int qty) { stock[id] += qty; }
};
```

---

**Q: Vehicle Factory.**

```cpp
class Vehicle {
protected:
    string vehicleId, vehicleNumber;
    VehicleType type;
public:
    Vehicle(string id, string num, VehicleType t)
        : vehicleId(id), vehicleNumber(num), type(t) {}
    VehicleType getType() const { return type; }
    virtual ~Vehicle() = default;
};

class Bike  : public Vehicle {
public: Bike(string id, string num) : Vehicle(id, num, VehicleType::BIKE) {} };
class Sedan : public Vehicle {
public: Sedan(string id, string num) : Vehicle(id, num, VehicleType::SEDAN) {} };
class SUV   : public Vehicle {
public: SUV(string id, string num) : Vehicle(id, num, VehicleType::SUV) {} };

class VehicleFactory {
public:
    static Vehicle* create(const string& type, const string& id, const string& num) {
        if (type == "BIKE")  return new Bike(id, num);
        if (type == "SEDAN") return new Sedan(id, num);
        if (type == "SUV")   return new SUV(id, num);
        throw invalid_argument("Unknown vehicle type: " + type);
    }
};
```