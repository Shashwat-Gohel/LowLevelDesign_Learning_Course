# Day 9 - Liskov Substitution Principle (LSP)

## Overview

Today I learned and practiced the **Liskov Substitution Principle (LSP)**, the third principle of SOLID design.

LSP focuses on designing inheritance hierarchies correctly. It ensures that a derived class can safely replace its base class without changing the correctness of the program.

In simple terms:

> If a class `Child` inherits from a class `Parent`, then objects of `Child` should be usable wherever objects of `Parent` are expected.

A child class should honor the behavior and promises made by its parent class.

---

## My Interview Shortcut

Whenever I evaluate an inheritance relationship, I ask two questions:

### Question 1

**Is Child really an IS-A Parent?**

If the answer is **No**:

**Incorrect:** Do not use inheritance.

---

### Question 2

**Can Child do everything Parent promises?**

If the answer is **No**:

**Incorrect:** LSP is violated.

---

### My LSP Thought Process

1. Identify the contract promised by the parent class.
2. Check whether every child class can fulfill that contract.
3. Ensure the child does not:

   * Throw unsupported-operation style exceptions
   * Change the expected behavior
   * Break client code
4. If a child cannot satisfy the parent's contract, the inheritance hierarchy is incorrect and should be redesigned.

---

# What I Worked On

* Learned the Liskov Substitution Principle (LSP)
* Understood behavioral correctness in inheritance
* Practiced identifying invalid inheritance hierarchies
* Refactored class designs to satisfy LSP
* Solved examples involving:

  * Vehicles
  * Birds
  * Payments
  * Documents

---

# Important Learnings

## 1. What LSP Means

LSP states that:

> Objects of a derived class should be replaceable with objects of their base class without affecting program correctness.

This means:

* Client code should not care whether it receives a parent object or a child object.
* The behavior should remain valid and predictable.
* Derived classes should preserve the expectations established by the base class.

---

## 2. When LSP Is Violated

LSP is violated when a child class:

* Cannot support a parent behavior
* Throws exceptions for expected operations
* Changes the meaning of the parent's contract
* Requires special handling in client code

When this happens, the inheritance hierarchy itself is usually wrong.

---

## 3. The Main Design Lesson

If all subclasses cannot support a parent method, then that method probably does not belong in the parent class.

Instead:

* Move the behavior into a more specialized abstraction.
* Keep only truly common behavior in the base class.

This usually results in cleaner and more accurate class hierarchies.

---

# File-by-File Explanation

---

## VehicleLSP.cpp

### Design

The base abstraction is:

```cpp
Vehicle
```

It defines one common capability:

```cpp
move()
```

A specialized abstraction is introduced:

```cpp
EngineVehicle
```

which extends `Vehicle` and adds:

```cpp
startEngine()
```

### Hierarchy

```text
Vehicle
│
├── EngineVehicle
│   ├── Car
│   └── Bike
│
└── Bicycle
```

---

### Why This Follows LSP

* Every vehicle can move.
* Only engine-powered vehicles can start an engine.
* A bicycle is not forced to implement engine-related behavior.

This makes the hierarchy behaviorally correct.

---

### run(EngineVehicle* e)

The helper function accepts only engine-based vehicles.

It can safely call:

```cpp
startEngine();
move();
```

because every `EngineVehicle` supports both operations.

---

### Main Flow

1. Create a `Car`.
2. Create a `Bike`.
3. Pass both into `run()`.
4. Create a `Bicycle`.
5. Use it through a `Vehicle*`.

The bicycle is never forced to support engine functionality.

---

## CodingTask1.cpp - Bird Example

### Bad Design

```cpp
Bird
│
├── Sparrow
└── Penguin
```

`Bird` defines:

```cpp
fly()
```

The problem:

```cpp
Penguin::fly()
```

throws an exception because penguins cannot fly.

This violates LSP because client code expects all birds to support flying.

---

### Refactored Design

```text
Bird
│
├── FlyingBird
│   └── Sparrow
│
└── Penguin
```

---

### Why This Fixes LSP

* All birds are still birds.
* Only birds that can actually fly inherit flying behavior.
* Penguins are no longer forced to pretend they can fly.

This keeps substitution safe and behaviorally correct.

---

## CodingTask2.cpp - Payment Example

### Design

The parent abstraction is:

```cpp
Payment
```

which defines:

```cpp
processPayment()
```

Derived classes:

* UPIpayment
* CardPayment
* WalletPayment
* MockPayment

---

### Why This Follows LSP

Every derived class:

```cpp
processPayment()
```

successfully fulfills the same contract.

Client code can work entirely through:

```cpp
Payment*
```

without knowing the concrete implementation.

---

### Main Flow

1. Create multiple payment objects.
2. Store them using `Payment*`.
3. Call `processPayment()`.

All payment types behave consistently.

This demonstrates proper substitutability.

---

## CodingTask3.cpp - Document Example

### Design

The base abstraction is:

```cpp
Document
```

which defines:

```cpp
open()
```

A specialized abstraction is:

```cpp
EditableDocs
```

which adds:

```cpp
write()
```

Derived classes:

* WordDocument
* ExcelDocument
* ReadOnly

---

### Hierarchy

```text
Document
│
├── EditableDocs
│   ├── WordDocument
│   └── ExcelDocument
│
└── ReadOnly
```

---

### Why This Follows LSP

* Every document can be opened.
* Only editable documents can be written to.
* Read-only documents are not forced to implement unsupported behavior.

This avoids the common mistake of giving all documents editing capabilities.

---

### Helper Functions

#### run(Document* doc)

```cpp
doc->open();
```

Requires only opening capability.

---

#### editDocument(EditableDocs* doc)

```cpp
doc->open();
doc->write();
```

Requires both opening and writing capabilities.

The function signatures clearly communicate the required behavior.

---

### Main Flow

1. Edit a `WordDocument`.
2. Edit an `ExcelDocument`.
3. Open a `ReadOnly` document.

The read-only document is never treated as editable.

---

# Quick LSP Checklist

Before using inheritance, ask:

* Is the child truly a parent type?
* Can the child support every promised parent behavior?
* Can client code replace the parent with the child without breaking?

If the answer to any of these questions is **No**, the hierarchy likely violates LSP.

---

# Why LSP Matters in Low-Level Design

LSP helps:

* Build correct inheritance hierarchies
* Prevent unsupported operations
* Improve polymorphism
* Reduce runtime surprises
* Create cleaner abstractions
* Improve maintainability

A well-designed hierarchy makes inheritance meaningful instead of forcing behavior that does not belong.

---

# Common Improvements

### Memory Management

Several examples allocate objects using:

```cpp
new
```

but do not delete them afterward.

Production-quality code should either:

* Call `delete`
* Use smart pointers (`unique_ptr`)

---

### Virtual Destructors

Base classes used polymorphically should define:

```cpp
virtual ~ClassName() = default;
```

to ensure proper cleanup through base pointers.

---

### Naming Consistency

Use consistent naming conventions across classes.

Example:

```cpp
UPIPayment
CardPayment
WalletPayment
```

instead of mixing different styles.

---

# Final Revision Note

LSP is not about inheritance syntax.

It is about behavioral correctness.

A child class should never weaken, remove, or invalidate promises made by its parent.

If a child cannot safely replace its parent, then the inheritance hierarchy needs redesign.
