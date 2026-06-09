# Day 15 - Observer Design Pattern

## What I worked on
- Learned the **Observer Design Pattern** (also known as Publish-Subscribe).
- Understood how to build a one-to-many dependency between objects, so when one object changes state, all its dependents are notified automatically.
- Practiced implementing observers for stock market alerts, order status tracking, and YouTube notifications.
- Learned how to manage subscriber lists dynamically.

---

## What Observer Pattern means in simple words
- **Observer Pattern** is like subscribing to a newspaper or a YouTube channel.
- If you want updates from a YouTube channel, you subscribe to it. When the creator uploads a video, you get a notification.
- You don't keep checking the channel every 5 minutes (which is called *polling*). Instead, the channel pushes the update to you when it's ready.
- The channel is the **Subject** (or Observable) and you are the **Observer**.

---

## In very simple words
- **Without Observer Pattern (Polling - Bad):**
  - Observers run a loop constantly asking the Subject: *"Is the price updated yet?"*
  - This wastes CPU cycles and resources.
  
- **With Observer Pattern (Event Driven - Good):**
  - Subject holds a list of Observers.
  - When something changes, Subject loops through the list and calls `observer->update()`.

---

## Why this pattern is needed
- **Loose Coupling:** The Subject doesn't need to know the specific class details of its observers. It only knows that they implement an `update()` method from the Observer interface.
- **Dynamic Relationships:** Observers can subscribe or unsubscribe at runtime.
- **Efficiency:** Prevents constant polling by relying on push notifications.

---

## Main idea of Observer Pattern
The pattern contains 2 main interfaces/parts:

### 1) Subject (Observable)
- The object containing the state we want to monitor.
- Maintains a list of observers.
- Provides methods to add (`subscribe` / `addObserver`), remove, and notify all observers.
- Example:
  - `Stock`
  - `Order`
  - `YtChannel`

### 2) Observer Interface + Concrete Observers
- **Observer Interface:** Defines the contract (usually an `update()` method) that the Subject calls.
- **Concrete Observers:** The actual entities that react to updates.
- Example:
  - `Investers` (Interface) -> `MobileUsers`, `EmailUsers` (Concrete)
  - `OrderObserver` (Interface) -> `Customer`, `Restaurant`, `DeliveryPartner` (Concrete)
  - `Subscriber` (Interface) -> `User` (Concrete)

---

## Real-life example
Think of a **Food Delivery App** (like UberEats or Zomato):
- You place an order.
- The order status changes: `Order Placed` -> `Preparing` -> `Out For Delivery` -> `Delivered`.
- Who needs to know about these changes?
  1. **Customer** (wants to know when their food is arriving).
  2. **Restaurant** (wants to know when to start preparing and when the delivery agent arrives).
  3. **Delivery Partner** (wants to know when to pick up the food).
- The `Order` is the **Subject**, and the Customer, Restaurant, and Delivery Partner are the **Observers**.

---

## General structure
```cpp
#include <vector>
#include <iostream>
using namespace std;

// 1. Observer Interface
class Observer {
public:
    virtual void update(string message) = 0;
    virtual ~Observer() = default;
};

// 2. Subject
class Subject {
private:
    vector<Observer*> observers;
public:
    void subscribe(Observer* obs) {
        observers.push_back(obs);
    }
    
    void notify(string message) {
        for (Observer* obs : observers) {
            obs->update(message);
        }
    }
};

// 3. Concrete Observer
class ConcreteObserver : public Observer {
private:
    string name;
public:
    ConcreteObserver(string name) : name(name) {}
    void update(string message) override {
        cout << name << " received: " << message << endl;
    }
};
```

---

## File-by-file explanation

### `CodingTask1.cpp`
- **Topic:** Stock Price Notification System.
- **Observer Interface:** `Investers` (note the spelling in the class definition: `Investers`) with `virtual void update()`.
- **Concrete Observers:**
  - `MobileUsers` (tracks subscriber by name and phone number)
  - `EmailUsers` (tracks subscriber by name and email)
- **Subject:** `Stock`
  - Keeps a vector of `Investers*`.
  - `investor(Investers* inv)` registers an investor.
  - `updatePrice()` prints that prices have been updated and calls `notifyAll()`.

---

### `CodingTask2.cpp`
- **Topic:** Multi-party Food Order Tracking.
- **Observer Interface:** `OrderObserver` with `virtual void update(string status)`.
- **Concrete Observers:**
  - `Customer` (prints received status prefixed with `[Customer]`)
  - `Restaurant` (prints received status prefixed with `[Restaurant]`)
  - `DeliveryPartner` (prints received status prefixed with `[Delivery Partner]`)
- **Subject:** `Order`
  - Keeps a list of observers.
  - Calling `updateStatus(status)` updates the internal state, prints the state change, and triggers `notifyAll()` to update all parties.

---

### `YoutubeNotification.cpp`
- **Topic:** YouTube Channel Upload alerts.
- **Observer Interface:** `Subscriber` with `virtual void update()`.
- **Concrete Observers:**
  - `User` (prints `[Name] Received Notification` on update)
- **Subject:** `YtChannel`
  - Maintains `vector<Subscriber*> Subscribers`.
  - `subscribe(Subscriber* sub)` registers a subscriber.
  - `uploadVideo()` prints `"Video Uploaded"` and notifies all subscribers.

---

## How to write Observer Pattern step by step

### Step 1: Define the Observer Interface
Create a common interface that all observers implement.
```cpp
class Observer {
public:
    virtual void update() = 0;
    virtual ~Observer() = default;
};
```

### Step 2: Define the Subject (Observable)
Create a class that maintains list of observers and notifies them.
```cpp
class Subject {
private:
    std::vector<Observer*> observers;
public:
    void attach(Observer* obs) {
        observers.push_back(obs);
    }
    void notifyAll() {
        for (auto obs : observers) {
            obs->update();
        }
    }
};
```

### Step 3: Implement Concrete Observers
Subclass the Observer interface.
```cpp
class ConcreteObserver : public Observer {
public:
    void update() override {
        // React to update
    }
};
```

### Step 4: Wire them up in `main()`
Instantiate the Subject and Observers, subscribe them, and trigger state changes.
```cpp
int main() {
    Subject subject;
    ConcreteObserver obs1;
    subject.attach(&obs1);
    
    // When state changes
    subject.notifyAll();
}
```

---

## Common mistakes / gotchas
- **Memory leaks / Dangling pointers:** If an observer is deleted/destructed but remains in the Subject's list, notifying it will cause a crash (access violation). Ensure you implement an `unsubscribe` method to safely remove observers before deletion.
- **Spelling:** Note the spelling of `Investers` class in `CodingTask1.cpp` (it uses `e` instead of `o` in Investors).
- **Circular Updates:** If an observer updates the subject inside its `update()` method, it can trigger another notification, leading to an infinite recursion crash.

---

## Summary
The **Observer Design Pattern** is the foundation of event-driven programming, decoupling publisher subjects from subscriber observers, ensuring that updates propagate efficiently and cleanly.
