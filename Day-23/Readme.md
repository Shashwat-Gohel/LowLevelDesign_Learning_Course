# Day 23 - ATM System Design: LLD Core Architecture (SDE-1 Revision Guide)

## What I worked on
- Initiated the **Low-Level Design (LLD)** and class architecture for an **Automated Teller Machine (ATM) System**.
- Identified core actors, domain entities, transaction records, and services suitable for an entry-level LLD round.
- Modeled the structural relationships (Inheritance, Composition, Aggregation, and Association) between components.
- Applied clean OOP concepts and simplified code structures.

---

## LLD Interview Core (SDE-1 Focus)
For an SDE-1 LLD interview, the interviewer is checking if you can:
1. Translate a real-world problem into a clean class structure.
2. Differentiate between structural relationships (e.g. Composition vs. Aggregation).
3. Connect classes cleanly (e.g., matching a Card to a BankAccount).
4. Adhere to basic SOLID principles (primarily SRP and LSP).

---

## Implementation Code
All C++ class setups and execution simulation are located in:
- **Source Code File:** [ATMSystem.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-23/ATMSystem.cpp)
- **Includes:** `BankAccount` system, `Card` authorization, `Transaction` logger, and the `ATM` controller.

---

## Entity Identification & Classification

### Core Domain Entities
- **BankAccount:** Represents the source of funds, tracking the balance and account holder details.
- **SavingsAccount:** Extends `BankAccount` to showcase standard class inheritance.
- **Card:** Holds identity keys (Card Number, PIN) and references a customer's `BankAccount`.
- **Transaction:** Logs individual actions (Inquiry, Withdrawal, Deposit) for receipts.
- **ATM:** Acts as the controller, managing active card sessions, PIN authentication, and cash dispensing.

---

## Structural Relationships (Class Diagram Concepts)

### 1. Inheritance (IS-A Relationship)
Specialized accounts inherit common account properties from a general base class:
```text
BankAccount (Base)
   └── SavingsAccount (Derived)
```
- **Reason:** `SavingsAccount` is a type of `BankAccount` containing a shared balance, owner information, and transaction tracking logic.

### 2. Composition (Strong Ownership - Parent Dies -> Child Dies)
The physical ATM owns its transactional history logs:
```text
ATM (Composite)
   └── Transaction (List of logs)
```
- **Reason:** The list of logs stored inside `transactionHistory` belongs directly to that specific `ATM` session tracker. If the `ATM` object is destroyed from memory, the session history list goes out of scope and is deleted with it.

### 3. Aggregation (Weak Ownership - Parent Dies -> Child Survives)
Cards and Bank Accounts have separate lifecycles and survive the physical ATM terminal class:
```text
Card ──(references)──> BankAccount
ATM ──(holds temporary reference)──> Card
```
- **Reason:** If the physical `ATM` terminal is shut down or destroyed, the customer's physical `Card` and remote `BankAccount` still exist.

### 4. Association (Uses-A / Knows-A Relationship)
Independent entities that communicate across separate domains:
- `Card` <-> `BankAccount` (A card points to an account; both exist independently).
- `Customer` <-> `ATM` (The customer interacts temporarily with the ATM terminal).

---

## Implementation Architecture Walkthrough
For the functional code structures, see the implementation in [ATMSystem.cpp](file:///c:/Users/hp/Desktop/LowLevelDesign_Learning_Course/Day-23/ATMSystem.cpp). The architectural classes are divided as follows:

### 1. Bank and Account Layer
- **`BankAccount`**: Acts as the base class protecting account variables (`balance`, `accountNumber`).
- **`SavingsAccount`**: Inherits from `BankAccount` using constructor chaining.

### 2. Physical & Session Controller Layer
- **`Card`**: Manages PIN checking and references the customer's linked account.
- **`ATM`**: Manages the cash available inside the machine, processes inputs (`insertCard`, `enterPIN`), checks session states, performs deposits/withdrawals, and maintains a local list of transaction receipts.
- **`Transaction`**: A simple structure capturing the ID, transaction type, and amount.

---

## SOLID Principles Applied

- **SRP (Single Responsibility Principle):**
  - `BankAccount` manages only funds and balance checks.
  - `Card` is only responsible for authenticating the input PIN.
  - `Transaction` handles only output detail formatting.
  - `ATM` coordinates operations and manages internal cash reserves.
- **LSP (Liskov Substitution Principle):** Any derived class (like `SavingsAccount`) can substitute the `BankAccount*` pointer inside `Card` and `ATM` operations without breaking functionality.

---

## Execution Workflows

### 1. Cash Withdrawal Flow
```text
[Customer] Inserts Card
       |
       v
[ATM] Stores Card Reference (Card Pointer)
       |
       v
[Customer] Enters PIN
       
[ATM] Calls card->validatePIN(pin)
       
[Customer] Requests Withdrawal (Amount)
       |
       v
[ATM] Checks cashAvailable and calls account->withdraw(amount)
       |
       v
[BankAccount] Checks balance and updates amount
       |
       v
[ATM] Deducts cashAvailable and dispenses bills
       |
       v
[ATM] Logs Transaction to history list
       |
       v
[Customer] Ejects Card
```

---

## Pre-Interview Revision Cheat-Sheet (SDE-1 Questions)

> **Tip:** **Q1: What is the difference between Composition and Aggregation in this design?**
> - **Answer:** 
>   - **Composition** represents strong ownership. In our code, `ATM` has composition over the `Transaction` objects in its history vector. If the `ATM` object is destroyed, the transaction history is also destroyed.
>   - **Aggregation** represents weak ownership. `Card` has aggregation over `BankAccount` (via a pointer `BankAccount*`). If the `Card` object is destroyed, the `BankAccount` object remains untouched.

> **Tip:** **Q2: Why did we use simple assignments in the constructor body instead of initializer lists?**
> - **Answer:** Constructor body assignment is the traditional OOP syntax (e.g. `this->variable = value` or simple assignments). It explicitly clarifies which parameters assign to which member variables, keeping the code simple and highly readable during interviews.

> **Tip:** **Q3: How is polymorphism used in the account structure?**
> - **Answer:** The base `BankAccount` class defines virtual methods for `withdraw` and `deposit`. Derived classes (like `SavingsAccount`) can override these functions while still being referenced by a base `BankAccount*` pointer.
