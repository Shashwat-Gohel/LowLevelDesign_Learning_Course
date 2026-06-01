# Day 4 - Polymorphism: Overloading, Overriding, Virtual Functions, Binding

## What I worked on
- Learned **polymorphism** in C++ through:
  - **Compile-time polymorphism**: method overloading
  - **Run-time polymorphism**: method overriding using `virtual` functions
- Understood the idea of **early/static binding** vs **late/dynamic binding**.
- Practiced designing APIs that switch behavior based on the actual object type (not the pointer type).

## Questions / tasks solved
- Method overloading with a `calculator::add()` function (2-arg and 3-arg variants). (`methodOverloading.cpp`)
- Early/static binding example using base pointer calling a method without `virtual`. (`EarlyBinding.cpp`)
- Run-time polymorphism with animals (`Animal` base + `Dog/Cat/Cow`) using `virtual` + `override`. (`Task1.cpp`)
- Run-time polymorphism with payments (`Payment` base + `UPIPayment/CardPayment/WalletPayment`). (`Task2.cpp`)

## Important learnings (revision notes)
### 1) Method overloading (compile-time polymorphism)
- Same method name, **different parameter list** in the same class.
- Compiler decides which function to call based on argument types/count.
- Example from today: `add(int,int)` vs `add(int,int,int)`.

### 2) Method overriding (run-time polymorphism)
- Child class redefines a parent method with the **same signature**.
- For true run-time polymorphism in C++, the parent method must be `virtual`.
- Use `override` in derived classes to catch signature mistakes at compile time.

### 3) Early (static) vs Late (dynamic) binding
- **Early/static binding**:
  - Happens when the method is **not virtual**.
  - The call is resolved using the **pointer/reference type** (e.g., `Employee*`).
  - In `EarlyBinding.cpp`, `Employee* emp = new Developer(); emp->work();` calls `Employee::work()` because `work()` is not `virtual`.
- **Late/dynamic binding**:
  - Happens when the base method is marked `virtual`.
  - The call is resolved using the **actual object type** at runtime (e.g., `Developer`).
  - In `Task1.cpp` and `Task2.cpp`, calls dispatch to the correct derived implementation.

### 4) Why this matters in LLD
- You can design code that depends on an abstraction (base class/interface) and still get correct behavior:
  - “Process payment” without knowing the exact payment type.
  - “Make sound” without knowing the exact animal type.

## Common pitfalls / improvements to remember
- Prefer `delete` for objects created with `new` (or better: use smart pointers later).
- Avoid naming variables the same as a class (in `Task2.cpp`, `Payment* Payment;` works but is confusing; prefer `Payment* payment;`).
- If a base class is intended to be used polymorphically, consider a **virtual destructor** as you progress.

