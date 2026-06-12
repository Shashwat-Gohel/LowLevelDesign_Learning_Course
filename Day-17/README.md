# Day 17 - Adapter Design Pattern

## What I worked on
- Learned the **Adapter Design Pattern** (also known as the **Wrapper Pattern**).
- Understood how to connect two incompatible interfaces without modifying their original source code.
- Practiced implementing the **Object Adapter** pattern in C++ using composition.
- Implemented multiple practical examples:
  - Third-party Payment Gateways (Razorpay, Stripe, PayPal).
  - Legacy Media Player integration.
  - GPS Navigation integration with Google Maps.

---

## What Adapter Pattern means in simple words
- Think of a physical **travel plug adapter**. If you buy a phone charger in the US, it has flat pins. If you travel to Europe, the wall socket expects round pins. The US plug cannot fit directly into the European socket.
- To make it work, you plug your charger into a **Travel Adapter**, and plug the adapter into the wall. 
- The adapter doesn't change how your charger or the wall power works; it simply translates the interface (flat pins to round pins).
- In software, the **Adapter Pattern** does exactly this: it converts the interface of a class (Adaptee) into another interface that the client expects (Target).

---

## In very simple words

### Without Adapter (Incompatible Interfaces - Won't Compile / Bad Design)
Imagine we have a checkout function expecting a `PaymentGateway` interface that uses `pay()`, but Stripe uses `processTransaction()`:
```cpp
// Client expects PaymentGateway
void checkout(PaymentGateway* gateway) {
    gateway->pay();
}

// But Stripe has a different interface and doesn't implement PaymentGateway
Stripe* stripe = new Stripe();
checkout(stripe); // **Incorrect:** Error: Incompatible type, cannot convert Stripe* to PaymentGateway*
```

### With Adapter (Using a Wrapper - Good Design)
We create a `StripeAdapter` class that implements `PaymentGateway` and internally wraps a `Stripe` object:
```cpp
// StripeAdapter wraps Stripe and implements PaymentGateway
PaymentGateway* gateway = new StripeAdapter();
checkout(gateway); //  Works perfectly! Internally, pay() calls processTransaction().
```

---

## Why this pattern is needed
1. **Third-Party Integrations:** When you buy or download a library, you cannot modify its source code. If its method names or parameters don't match your system's interfaces, you use an adapter.
2. **Reusability of Legacy Code:** When you have old, well-tested classes (legacy code) that need to work in a new system with modern interfaces, wrapping them is safer than rewriting them.
3. **Single Responsibility Principle (SRP):** You separate the interface conversion code from the main business logic.
4. **Open-Closed Principle (OCP):** You can write new adapters for new third-party tools/libraries without touching the existing client code.

---

## Main idea of Adapter Pattern
There are 4 main actors in the pattern:
1. **Client:** The program that uses the Target interface (e.g., our `main` function).
2. **Target (Interface):** The interface that the client expects and communicates with (e.g., `PaymentGateway`).
3. **Adaptee (Service):** The third-party or legacy class with the incompatible interface that needs adapting (e.g., `Stripe`, `Razorpay`, `GoogleMaps`).
4. **Adapter:** The class that implements the **Target** interface and wraps the **Adaptee** object, translating Target calls into Adaptee calls.

```mermaid
classDiagram
    class Client {
    }
    class Target {
        <<interface>>
        +pay() void
    }
    class Adaptee {
        +processTransaction() void
    }
    class Adapter {
        -Adaptee adaptee
        +pay() void
    }
    Client --> Target : Uses
    Adapter --|> Target : Inherits / Implements
    Adapter --> Adaptee : Wraps (Composition)
```

---

## File-by-file explanation

### [AdapterExample.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-17/AdapterExample.cpp)
- **Topic:** Basic Razorpay gateway adapter.
- **Target:** `PaymentGateway` (defines virtual `pay() = 0`).
- **Adaptee:** `Razorpay` (has `makepayment()`).
- **Adapter:** `RazorpayAdapter` (inherits `PaymentGateway`, contains `Razorpay` as a private member, and maps `pay()` to `razorpay.makepayment()`).

### [MediaPlayerAdapter.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-17/MediaPlayerAdapter.cpp)
- **Topic:** Adapting a legacy player to a new media application.
- **Target:** `MediaPlayer` (defines virtual `play() = 0`).
- **Adaptee:** `LegacyPlayer` (has `startMedia()`).
- **Adapter:** `MediaAdapter` (maps `play()` to `legacyPlayer.startMedia()`).

### [NavigationAdapter.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-17/NavigationAdapter.cpp)
- **Topic:** Wrapping GPS / navigation software.
- **Target:** `Navigation` (defines virtual `navigate() = 0`).
- **Adaptee:** `GoogleMaps` (has `findRoute()`).
- **Adapter:** `GoogleMapAdapter` (maps `navigate()` to `googleMaps.findRoute()`).

### [InterviewQuestion.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-17/InterviewQuestion.cpp)
- **Topic:** Multiple payment gateway support.
- **Target:** `PaymentGateway`
- **Adaptees:** `Razorpay` (`makepayment()`), `Stripe` (`processTransaction()`), and `Paypal` (`executePayment()`).
- **Adapters:** `RazorpayAdapter`, `StripeAdapter`, and `PaypalAdapter`.
- **Main Flow:** Demonstrates clean interface polymorphism. The system interacts only with the `PaymentGateway` pointers, enabling it to swap between Stripe, PayPal, and Razorpay seamlessly at runtime.

---

## How to write Adapter Pattern step by step

### Step 1: Create the Target Interface (What your client expects)
```cpp
class Target {
public:
    virtual void request() = 0;
    virtual ~Target() = default;
};
```

### Step 2: Define the Adaptee (The class you want to wrap)
```cpp
class Adaptee {
public:
    void specificRequest() {
        cout << "Specific request handled!" << endl;
    }
};
```

### Step 3: Create the Adapter (Implements Target, wraps Adaptee)
```cpp
class Adapter : public Target {
private:
    Adaptee adaptee; // Composition: hold an instance of Adaptee
public:
    void request() override {
        // Translate the call
        adaptee.specificRequest();
    }
};
```

### Step 4: Use it in `main()`
```cpp
int main() {
    Target* target = new Adapter();
    target->request(); // Client calls standard method, adapter routes it to Adaptee
    delete target;
    return 0;
}
```

---

## Class Adapter vs Object Adapter

> **Note:** There are two flavors of the Adapter Pattern:
> 1. **Object Adapter (Composition - Recommended):** The adapter implements the target interface and contains an *instance* of the adaptee. (This is what is used in our code files).
> 2. **Class Adapter (Inheritance):** The adapter uses *multiple inheritance* (inherits from both the Target class and the Adaptee class). 
>    - **Warning:** **Drawback:** It is tightly coupled to both classes and is generally discouraged in C++ due to the complexities of multiple inheritance (e.g., name clashes, diamond problem).

---

## Common mistakes / gotchas
- **Missing Virtual Destructor:** When delete is called on a pointer to the Target class (e.g. `PaymentGateway*`), the adapter's destructor won't run unless the Target interface has a `virtual ~Target() = default;`. Always define virtual destructors for interfaces!
- **Over-Adapting:** Don't write adapters for everything. If you own both classes and can easily change them to share an interface, change them instead of adding wrapper overhead.
- **Adding logic inside the Adapter:** An adapter is meant to *translate* interfaces. Do not add complex business logic inside the adapter, keep it focused strictly on interface mapping.

---

## Summary
The **Adapter Design Pattern** is structural. It uses **composition** (wrapping) to bridge the gap between two incompatible interfaces, ensuring reusable and decoupled integration of third-party APIs and legacy libraries.
