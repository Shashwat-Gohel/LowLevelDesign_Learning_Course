# ATM System - Complete LLD Interview Guide

## 📌 Problem Statement

Design a robust, secure, and state-driven Low-Level Design (LLD) for an **Automated Teller Machine (ATM) System**.

The system must support the following core capabilities:
* **User Authentication:** Card validation via secure PIN entry.
* **Transactions:** Balance Inquiry, Cash Withdrawal, and Cash Deposit.
* **Hardware Interfacing:** Card Reader, Cash Dispenser, Keypad, Screen, and Receipt Printer.
* **Cash Dispensation Management:** Dispensing correct currency denominations and maintaining inventory of cash notes (e.g., $100, $50, $20, $10).
* **State Management:** Modeling the various operational states of the ATM machine dynamically.

---

## 🧭 How to Answer in an LLD Interview

When an interviewer asks you to **"Design an ATM System"**, **DO NOT** jump straight to coding class skeletons. Follow this sequential, structured workflow to demonstrate professional design thinking:

```mermaid
flowchart TD
    1(1. Requirement Clarification) --> 2(2. Entity Identification)
    2 --> 3(3. Responsibility Assignment)
    3 --> 4(4. Relationship Modeling)
    4 --> 5(5. Behavior Identification)
    5 --> 6(6. SOLID Analysis)
    6 --> 7(7. Design Pattern Discussion)
    7 --> 8(8. Class Design)
    8 --> 9(9. Complete Code Implementation)
```

---

## 🛠️ Step 1: Requirement Clarification

Before modeling, clarify constraints and requirements to bound the scope of the ATM system:

| Scope/Category | Interviewer Question | Target Assumption |
| :--- | :--- | :--- |
| **Supported Transactions** | What operations should the ATM support? | PIN verification, Balance Inquiry, Cash Withdrawal, and Cash Deposit. |
| **Denomination Strategy** | How should cash notes be dispensed? | Support $100, $50, $20, and $10 bills, selecting notes dynamically to fulfill the amount. |
| **Card Retention** | What happens if a card fails authentication multiple times? | Retain the card physically after 3 failed PIN attempts for security. |
| **Network & Database** | Does the ATM talk directly to a bank database? | No, the ATM acts as a terminal communicating securely with a remote `BankService` API gateway. |
| **Concurrent Access** | Can multiple transactions run simultaneously? | No, a single ATM processing sequence is strictly sequential and single-user per session. |

---

## 🏷️ Step 2: Identify Entities

Extract domain entities by isolating the **nouns** from our requirements.

### Core Domain & Hardware Components:
* **`ATM`**: The central machine coordinator.
* **`Card`**: Holds card number, expiry, CVV, and links to an `Account`.
* **`Account`**: Represents customer bank account details (Checking/Savings) and balance.
* **`CardReader`**: Reads card details and handles physical eject/retain.
* **`CashDispenser`**: Manages note counts and dispatches currency.
* **`Keypad`** / **`Screen`** / **`Printer`**: Peripheral IO controllers.
* **`BankService`**: Central bank communication interface.
* **`Transaction`** *(Abstract)* $\rightarrow$ Derived: **`Withdrawal`**, **`Deposit`**, **`BalanceInquiry`**.

---

## 📋 Step 3: Responsibility Assignment

Assign responsibilities to each entity, keeping the boundaries focused to respect the **Single Responsibility Principle (SRP)**.

### `ATM`
* **Responsibilities:**
  * Coordinates internal hardware parts.
  * Tracks operational state transitions (Idle, Card Read, Authenticated, etc.).
  * Holds total cash balance.

### `CardReader`
* **Responsibilities:**
  * Captures information from card chips/magnetic strips.
  * Locks and retains the card in case of security breaches.
  * Ejects the card when transactions finish.

### `CashDispenser`
* **Responsibilities:**
  * Manages the internal physical cash notes inventory.
  * Runs algorithms to determine how to fulfill requested withdrawal amounts using the available note counts.

### `ATMState` *(Interface & Concrete Classes)*
* **Responsibilities:**
  * Context-specific business logic. For example, blocking transactions if in `IdleState` or dispensing cash only if in `AuthenticatedState`.

### `BankService`
* **Responsibilities:**
  * Handles secure API calls to verify PINs and check accounts.
  * Authorizes, commits, or rolls back account transactions.

---

## 🔗 Step 4: Relationship Modeling

Designing an ATM requires handling complex transitions and hardware composition.

```mermaid
classDiagram
    class ATM {
        -ATMState currentState
        -CardReader cardReader
        -CashDispenser cashDispenser
        -Screen screen
        -Keypad keypad
        -Printer printer
        -BankService bankService
        +changeState(ATMState state)
        +insertCard(Card card)
        +enterPin(int pin)
        +selectTransaction(TransactionType type)
        +executeTransaction()
        +ejectCard()
    }
    class ATMState {
        <<interface>>
        +insertCard(Card card)
        +enterPin(int pin)
        +selectTransaction(TransactionType type)
        +dispenseCash(double amount)
        +cancel()
    }
    class IdleState
    class HasCardState
    class HasPinState
    class SelectTransactionState
    class DispensingState
    
    class CardReader {
        +readCard() Card
        +ejectCard()
        +retainCard()
    }
    class CashDispenser {
        -Map~Denomination, Integer~ cashInventory
        +dispenseCash(double amount) boolean
        +canDispense(double amount) boolean
    }
    
    class Transaction {
        <<abstract>>
        -String transactionId
        -Date timestamp
        -Account account
        +execute()*
    }
    class Withdrawal {
        -double amount
        +execute()
    }
    class Deposit {
        -double amount
        +execute()
    }
    class BalanceInquiry {
        +execute()
    }
    
    ATM "1" *-- "1" CardReader : Composition (Strong Ownership)
    ATM "1" *-- "1" CashDispenser : Composition (Strong Ownership)
    ATM "1" *-- "1" ATMState : Composition
    ATMState <|.. IdleState : Realizes
    ATMState <|.. HasCardState : Realizes
    ATMState <|.. HasPinState : Realizes
    ATMState <|.. SelectTransactionState : Realizes
    ATMState <|.. DispensingState : Realizes
    ATM "*" --> "1" BankService : Association
    Transaction <|-- Withdrawal : Inheritance
    Transaction <|-- Deposit : Inheritance
    Transaction <|-- BalanceInquiry : Inheritance
```

### Key Relationships Explained:
* **Composition (ATM ↔ Components):** The ATM composite class physically owns `CardReader`, `CashDispenser`, `Screen`, `Keypad`, and `Printer`. Removing the physical machine destroys all nested components.
* **State Pattern (ATM ↔ ATMState):** The ATM delegation references an `ATMState` object. It changes behavior dynamically by changing the concrete state subclass assigned to it.
* **Inheritance (Transaction Hierarchy):** Specialized transactions (`Withdrawal`, `Deposit`, `BalanceInquiry`) inherit common execution traits from the parent `Transaction` abstraction.

---

## ⚡ Step 5: Identify Behaviors

Core behaviors mapped to functional classes:

* **`ATM`**:
  * `insertCard(Card c)`
  * `enterPin(int pin)`
  * `selectTransaction(TransactionType type)`
  * `executeTransaction()`
  * `cancelTransaction()`
* **`CashDispenser`**:
  * `canDispense(double amount)`
  * `dispenseCash(double amount)`
  * `replenishCash(Map notes)`
* **`BankService`**:
  * `authenticatePin(Card c, int pin)`
  * `isValidCard(Card c)`
  * `processTransaction(Transaction t)`

---

## 🏛️ SOLID Principles Applied

Applying SOLID principles prevents design rigidities and keeps the codebase robust:

### 1. Single Responsibility Principle (SRP)
* The ATM class doesn't handle bank database queries or calculate bill distribution. Card reading (`CardReader`), screen rendering (`Screen`), bank validation (`BankService`), and note dispensation (`CashDispenser`) are isolated in their own classes.

### 2. Open-Closed Principle (OCP)
* If the bank wants to introduce a new transaction type (like `FundTransfer`), we can create a `FundTransfer` class inheriting from `Transaction` and plug it in without altering the core `ATM` execution framework.

### 3. Liskov Substitution Principle (LSP)
* Subclasses like `Withdrawal` or `BalanceInquiry` can substitute the abstract parent class `Transaction` anywhere in the execution cycle without crashing the system logic.

### 4. Interface Segregation Principle (ISP)
* Dynamic states define an `ATMState` interface containing all operations. If a state doesn't support a specific action (e.g. inserting card while already processing), it throws a restricted operation exception, ensuring clean interface implementation contracts.

### 5. Dependency Inversion Principle (DIP)
* The `ATM` depends on abstractions like `ATMState` interface and `BankService` interface rather than concrete state instances or a direct connection to a specific bank's local database.

---

## 🎨 Design Patterns Used

### 1. State Design Pattern (Essential)
* **Problem:** An ATM goes through multiple states: *Idle*, *Card Read*, *PIN Entered*, *Transaction Selected*, *Dispensing*, *Maintenance*. Managing this with `if-else` or `switch` blocks leads to complex, unmaintainable state trees.
* **Solution:** Encapsulate state behavior inside polymorphic subclasses of a unified `ATMState` interface. The `ATM` class delegates calls to the active state object.
* **Benefits:** Removes complex conditional logic. Adding a new state (e.g., *Out Of Cash*) only requires adding a new `ATMState` implementation.

### 2. Chain of Responsibility Pattern
* **Problem:** The cash dispenser must decide how many bills of each denomination ($100, $50, $20, $10) to dispense to fulfill a withdrawal request.
* **Solution:** Create chain handlers: `HundredHandler` $\rightarrow$ `FiftyHandler` $\rightarrow$ `TwentyHandler` $\rightarrow$ `TenHandler`. Each handler processes its maximum capacity of notes and passes the remainder down to the next handler.
* **Benefits:** Modularizes dispensing rules. Changing notes composition doesn't affect the ATM or transaction caller logic.

### 3. Factory Pattern
* **Problem:** Creating the concrete transaction classes inside the ATM couples the machine code to the transaction subclasses.
* **Solution:** Introduce a `TransactionFactory` containing a method `createTransaction(TransactionType type)`.
* **Benefits:** Encapsulates the instantiation logic and isolates dependencies.

---

## 🙋 Common Interview Follow-up Questions

### Q1: How do you handle a system failure mid-transaction (e.g., power failure or cash jam)?
> Transactions must be **atomic**. We track transactions in a persistent ledger (log/journal) before dispensing cash. If the hardware fails to dispense notes:
> 1. The dispenser throws a hardware failure alert.
> 2. The `BankService` rolls back the debit request.
> 3. An entry is recorded in the ATM's local journal database for reconciliation.

### Q2: How does the ATM dispenser resolve notes using Chain of Responsibility?
> We build chain processors: `Dollar100Dispenser` $\rightarrow$ `Dollar50Dispenser` $\rightarrow$ `Dollar20Dispenser` $\rightarrow$ `Dollar10Dispenser`. When a request is received (e.g., withdraw $170):
> 1. `Dollar100Dispenser` dispenses 1 note of $100 (Remaining: $70).
> 2. `Dollar50Dispenser` dispenses 1 note of $50 (Remaining: $20).
> 3. `Dollar20Dispenser` dispenses 1 note of $20 (Remaining: $0).
> 4. The chain returns success. If a handler runs out of notes, it passes the full remainder down the chain.

### Q3: How do we support debiting cards from other banks?
> The `ATM` does not communicate directly with the local bank DB. It uses the `BankService` as an adapter, which routes transaction requests to payment networks (e.g., Visa, MasterCard, Plus Network) using standard messages (e.g., ISO 8583 protocol).

### Q4: How do you handle race conditions when two ATMs withdraw from the same account simultaneously?
> We enforce locking mechanisms at the **Bank Server database layer** (Optimistic locking or pessimistic row locking on the `Account` table). The ATM acts as a client terminal and is not responsible for distributed system locks.

---

## ⚠️ Common Mistakes to Avoid

> [!WARNING]
> **Mistake 1: Giant Switch Statements for States**
> Implementing states via `switch(currentState)` inside the ATM class. This is hard to maintain and prone to bugs when adding new states. Use the **State Pattern**.

> [!WARNING]
> **Mistake 2: Hardcoded Cash Dispensation**
> Writing direct division logic inside the `ATM` class to dispense notes. Use **Chain of Responsibility** to decouple cash handling logic from the main controller.

> [!WARNING]
> **Mistake 3: Direct Bank Database Connection**
> Allowing the `ATM` class to directly connect to and manipulate bank account databases. The ATM must communicate with a high-level API proxy wrapper (`BankService`).

> [!WARNING]
> **Mistake 4: Missing Ledger/Journal Log**
> Designing the ATM without a local audit system. Since physical cash is involved, every hardware operation (reading, card intake, note count, eject) must be logged locally for security audit purposes.

---

## 🏁 Final Interview Summary

When designing an ATM system, follow this sequence:
1. **Clarify Requirements:** Supported transactions, card locks, cash notes.
2. **Identify Entities:** ATM, Card, Account, CardReader, CashDispenser, ATMState, BankService.
3. **Assign Responsibilities:** Separate hardware controls from transaction logic (SRP).
4. **Model Relationships:** ATM composed of hardware parts; ATM delegates behavior to ATMState (State Pattern).
5. **Apply SOLID Principles:** Decouple transaction types and state configurations.
6. **Apply Design Patterns:** State Pattern for operations, Chain of Responsibility for dispensing bills.
7. **Refine Class Structure and Write Code.**
