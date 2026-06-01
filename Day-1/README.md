# Day 1 - Classes, Constructors, Encapsulation (Basics)

## What I worked on
- Created simple C++ classes (`Student`, `Car`, `BankAccount`) and instantiated objects.
- Practiced **constructors** (default + parameterized) and the idea of **constructor overloading**.
- Practiced **access modifiers** and why `private` data needs controlled access.

## Questions / tasks solved
- Build a `Car` class with data members + a `display()` method. (`Coding_Questions.cpp`)
- Build a `BankAccount` with `deposit()`, `withdraw()`, and `getBalance()`. (`Coding_Questions.cpp`, `accessModifier.cpp`)
- Create a `Student` class and understand different constructor types + object creation styles. (`Basics.cpp`)

## Important learnings (revision notes)
### 1) Class vs Object
- **Class** = blueprint; **Object** = instance created from it.
- Data members store state; member functions implement behavior.

### 2) Constructors
- **Default constructor** initializes members when an object is created with no arguments.
- **Parameterized constructor** initializes members using provided values.
- **Constructor overloading**: multiple constructors with different parameter lists.

### 3) Access modifiers (encapsulation)
- `private`: hide internal state (e.g., `balance`) to prevent invalid updates.
- `public`: expose safe operations (e.g., `deposit`, `withdraw`, `getBalance`).
- Encapsulation = keep state private + provide controlled methods for changes.

### 4) Object creation: stack vs heap
- **Stack**: `Student s;` automatically cleaned up at scope end.
- **Heap**: `Student* s = new Student();` must be released with `delete s;` (to avoid leaks).

## Common pitfalls I noticed
- Redeclaring the same class name multiple times in one `.cpp` won’t compile (my `Basics.cpp` is more like notes/examples).
- Always validate updates to state (e.g., avoid negative deposit/withdraw, enforce constraints).
