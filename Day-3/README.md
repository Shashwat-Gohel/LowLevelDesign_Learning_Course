# Day 3 - Inheritance, Overriding, and "IS-A" Modeling

## What I worked on
- Practiced **inheritance syntax** and how child classes reuse base members.
- Practiced **types of inheritance** (single, multilevel, hierarchical) via examples.
- Implemented **method overriding** (child redefines a parent method).
- Built small OOP tasks using inheritance and overriding.

## Questions / tasks solved
- Basic inheritance: `Car : public Vehicle`. (`InheritanceSyntax.cpp`)
- Types of inheritance examples:
  - Single: `Car : Vehicle`
  - Multilevel: `ElectricCar : Car : Vehicle`
  - Hierarchical: `Truck : Vehicle`, `TwoWheeler : Vehicle`. (`Types_of_Inheritance.cpp`)
- Method overriding example: `Dog::sound()` overrides `Animal::sound()`. (`methodOverriding.cpp`, `codingTask1.cpp`)
- Employee hierarchy with overridden `work()`:
  - `Developer`, `Manager`, `Tester` override `Employee::work()`. (`codingTask.cpp`)
- Inherited display + calling base version via scope resolution:
  - `vehicle::display()` called inside `Car::display()`. (`codingTask2.cpp`)

## Important learnings (revision notes)
### 1) Inheritance = “IS-A”
- Use inheritance when the relationship is truly **IS-A**:
  - `Car IS-A Vehicle`
  - `Developer IS-A Employee`
- If it’s not IS-A, prefer composition (HAS-A).

### 2) Method overriding (runtime behavior concept)
- Child class can **redefine** a method with the same signature.
- Calling base implementation explicitly is possible:
  - `BaseClass::method()` (I used `vehicle::display()` in `codingTask2.cpp`).

### 3) Method overloading (compile-time behavior concept)
- Same method name, **different parameter list** (number/type/order of params) in the *same class*.
- Used to offer multiple ways to perform the “same action”:
  - Example idea: `print()`, `print(string)`, `print(string,int)`
- Note: this day’s code focuses on inheritance/overriding; overloading is a separate concept (commonly grouped with polymorphism).

### 4) Access in inheritance
- `protected` members (like `salary`) are accessible in derived classes but still hidden from outside code.

## Design reminders (from my notes)
- Which data belongs to everyone (base class) vs only one type (derived)?
- What should be `private`?
- What can become invalid and needs validation?
- Is it **IS-A** (inheritance) or **HAS-A** (composition)?
