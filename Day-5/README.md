# Day 5 - Abstraction: Abstract Classes and Pure Virtual Functions

## What I worked on
- Learned **abstraction** in C++ using **abstract classes** and **pure virtual functions**.
- Understood how to hide implementation details and expose only the required behavior through a common interface.
- Practiced modeling real-world problems where different classes share the same action but implement it differently.

## Questions / tasks solved
- Basic abstraction example with a `payment` base class and `UpiPayment` / `cardPayment` derived classes. (`abstraction.cpp`)
- Notification system using a `Notification` abstract base class with SMS, Email, and Push implementations. (`CodingTask.cpp`)
- Shape area calculator using a `Shape` abstract base class with `circle`, `rectangle`, and `square` implementations. (`CodingTask2.cpp`)

## Important learnings (revision notes)
### 1) Abstraction in C++
- Abstraction means showing only the **essential features** and hiding the internal implementation.
- In C++, abstraction is commonly achieved using **abstract classes** and **pure virtual functions**.
- This helps us design cleaner and more maintainable code.

### 2) Abstract class
- A class becomes an **abstract class** when it contains at least one **pure virtual function**.
- Objects of an abstract class **cannot be created directly**.
- It acts as a blueprint for derived classes.

### 3) Pure virtual function
- A pure virtual function is written like this: `virtual void send() = 0;`
- It declares a function that **must be implemented** by every derived class.
- This enforces a common contract across multiple child classes.

### 4) Real benefit in LLD
- We can write code against a base abstraction and still allow different implementations:
  - â€œProcess paymentâ€ through different payment modes.
  - â€œSend notificationâ€ through SMS, Email, or Push.
  - â€œCalculate areaâ€ for different shapes.
- This improves flexibility, reusability, and extensibility.

## Common pitfalls / improvements to remember
- If a base class is used polymorphically, adding a **virtual destructor** is a good habit.
- Objects created with `new` should be cleaned up with `delete`, or later replaced with smart pointers.
- Class names are usually written in **PascalCase** in C++ (`Circle`, `Rectangle`, `Square`) for readability and convention.
- In `abstraction.cpp`, the abstract base is defined correctly, but `main()` does not yet create objects and call `processPayment()` like the other task files do.
