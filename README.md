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
