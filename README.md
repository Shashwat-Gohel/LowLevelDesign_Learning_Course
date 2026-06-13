# Low Level Design (LLD) Learning - Day-wise Notes + Code

This repository contains my **day-wise Low Level Design (LLD)** using **C++**.
It’s designed for two use cases:

- **Daily progress tracking**: small focused concepts + practice problems
- **Fast revision before interviews**: one quick read per day to recall concepts, pitfalls, and patterns

Each `Day-*` folder includes:

- C++ practice code for that day
- A `README.md` that summarizes:
  - what I learned
  - what question(s) I solved
  - key interview-ready takeaways for quick revision

## Repo structure

- `Day-1/`, `Day-2/`, ...: day-wise learning folders
- Each day folder typically contains:
  - `*.cpp` source files (concept demos + small tasks)
  - `README.md` (the “revision sheet” for that day)
  - `*.exe` (compiled outputs, if present)

## Day-wise index (quick navigation)

| Day   | Topics / Learning                                                                                                           | Folder           |
| ----- | --------------------------------------------------------------------------------------------------------------------------- | ---------------- |
| Day-1 | Classes & objects, constructors (default/parameterized/overloading), access modifiers basics, stack vs heap object creation | [`Day-1`](Day-1) |
| Day-2 | Encapsulation using getters/setters, validation + invariants, safe state updates (`marks`, `age`, `price`, `balance`)       | [`Day-2`](Day-2) |
| Day-3 | Inheritance syntax, types of inheritance, method overriding, `protected`, calling base method with `Base::method()`         | [`Day-3`](Day-3) |
| Day-4 | Polymorphism: Overloading, Overriding, Virtual Functions, Binding | [`Day-4`](Day-4) |
| Day-5 | Abstraction: Abstract Classes and Pure Virtual Functions | [`Day-5`](Day-5) |
| Day-6 | Relationships in OOP: Association, Aggregation, and Composition | [`Day-6`](Day-6) |
| Day-7 | SRP and Cohesion in Object-Oriented Design| [`Day-7`](Day-7) |
| Day-8 | Open Closed Principle (OCP)| [`Day-8`](Day-8) |
| Day-9 | Liskov Substitution Principle (LSP)| [`Day-9`](Day-9) |
| Day-10 | Interface Segregation Principle (ISP) | [`Day-10`](Day-10) |
| Day-11 | Dependencies Inversion Principle (DIP)| [`Day-11`](Day-11) |
| Day-12 | Singleton Design Pattern| [`Day-12`](Day-12) |
| Day-13 | Factory Design Pattern| [`Day-13`](Day-13) |
| Day-14 | Strategy Design Pattern| [`Day-14`](Day-14) |
| Day-15 | Observer Design Pattern| [`Day-15`](Day-15) |
| Day-16 | Builder Design Pattern| [`Day-16`](Day-16) |
| Day-17 | Adapter Design Pattern| [`Day-17`](Day-17) |
| Day-18 | UML, Requirement Analysis & LLD Design Thinking| [`Day-18`](Day-18) |
| Day-19 | Library Management System | [`Day-19`](Day-19) |
| Day-20 | MasterKey Any LLD Interview Design Questions and Answers | [`Day-20`](Day-20) |
| Day-21 | Parking Lot System: Core Structure & Domain Modeling | [`Day-21`](Day-21) |
| Day-22 | Parking Lot System: Ticketing & Pricing Strategies| [`Day-22`](Day-22) |
| Day-23 | ATM System Design: LLD Core Architecture (SDE-1 Revision Guide)| [`Day-23`](Day-23) |
| Day-24 | Movie Ticket Booking System (LLD Interview)| [`Day-24`](Day-24) |
| Day-25 | Hotel Management System - SDE 1 Interview Revision Notes| [`Day-25`](Day-25) |
| Day-26 | Cab Booking System (Uber / Ola) - LLD Interview| [`Day-26`](Day-26) |
| Day-27 | Splitwise (Expense Sharing System) - LLD Interview| [`Day-27`](Day-27) |
| Day-28 | E-Commerce System (Amazon / Flipkart) - LLD Interview| [`Day-28`](Day-28) |
| Day-29 | Universal LLD Interview Framework| [`Day-29`](Day-29) |
| Day-30 | TOP Interview Question For Each Topic Learned| [`Day-30`](Day-30) |

## How to use this repo (revision mode)

- Pick a topic from the table above.
- Open that day’s folder and read its `README.md` first.
- Then skim the `.cpp` files for examples.

## How to run the code (Windows + g++)

If you have `g++` installed (MinGW / MSYS2 / etc.):

- Compile:
  - `g++ .\Day-1\Basics.cpp -o .\Day-1\Basics.exe`
- Run:
  - `.\Day-1\Basics.exe`

## Notes / conventions

- Some `.cpp` files are written like **learning notes** (multiple small examples in one file). If something doesn’t compile, treat it as reference snippets and copy the relevant part into a clean file.
- The goal is correctness + clarity, not advanced C++ features (yet).
w
