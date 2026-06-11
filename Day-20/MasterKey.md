# 🗝️ Master Key: Low-Level Design (LLD) Interview Cheat Sheet

This guide serves as a comprehensive, structured framework for cracking any Low-Level Design (LLD) interview. Use it as a mental model and a quick revision sheet.

---

## 🧭 The Core Interview Flow

When presented with an LLD problem, execute these steps sequentially. Never skip ahead directly to coding.

```mermaid
flowchart TD
    req[1. Requirement Clarification] --> ent[2. Entity Identification]
    ent --> resp[3. Responsibility Assignment]
    resp --> rel[4. Relationship Modeling]
    rel --> beh[5. Behavior Identification]
    beh --> solid[6. SOLID Principles Check]
    solid --> pat[7. Design Pattern Check]
    pat --> class[8. Class Diagram & API Design]
    class --> code[9. Clean Code Implementation]

    style req fill:#4A90E2,stroke:#357ABD,stroke-width:2px,color:#fff
    style code fill:#2ECC71,stroke:#27AE60,stroke-width:2px,color:#fff
```

---

## 🛠️ Step 1: Requirement Clarification

Do not make assumptions. Actively ask questions to scope down the system.

> [!IMPORTANT]
> **Key Questions to Ask the Interviewer:**
> * **Core Features:** "What are the primary use cases we want to support in the next 30 minutes?"
> * **User Actions:** "What operations can actor X perform? What about actor Y?"
> * **Out of Scope:** "Are features like payment processing, notifications, or user registration in scope, or can we mock them?"
> * **System Constraints:** "Do we have any physical limits (e.g. max floors, limited currency notes, static capacities)?"
> * **Extensibility:** "Are there any future integrations or extensions we should design for (e.g. new vehicle types, different payment gateways)?"

---

## 🏷️ Step 2: Entity Identification

Scan the requirements for **nouns** and group them into these five design buckets:

### 🗂️ Entity Classification Matrix

| Category | Definition | Standard Interview Examples |
| :--- | :--- | :--- |
| **A. Actors** | Who (or what system) initiates actions? | `Customer`, `Driver`, `Admin`, `Librarian`, `Member` |
| **B. Business Objects** | What core domain elements are being managed or tracked? | `Order`, `Booking`, `Ride`, `Room`, `Movie`, `Vehicle`, `Book` |
| **C. Records / History** | What transactional data or audit trails must we store? | `Transaction`, `BorrowRecord`, `BookingHistory`, `PaymentReceipt` |
| **D. Containers** | Where are objects physically or logically grouped? | `Library`, `Hotel`, `Theatre`, `ParkingLot`, `ParkingFloor` |
| **E. Services** | What business logic doesn't fit inside a single entity? | `PaymentService`, `NotificationService`, `FeeCalculator`, `SearchEngine` |

---

## 📋 Step 3: Responsibility Assignment

For each identified entity, define its data boundaries and functional limits.

> [!TIP]
> **Rules for Clean Responsibility Design:**
> * **Single Responsibility Principle (SRP):** One class = One reason to change.
> * **Encapsulation:** Entities should own their data and validate their own invariants (e.g., a `ParkingSpot` updates its own `isOccupied` state; a `ParkingLot` should not directly modify a spot's internal boolean).
> * **Define Non-Responsibilities:** Document what a class should **NOT** do. For example, a `ParkingLot` coordinates spots but does not calculate fees.

---

## 🔗 Step 4: Relationship Modeling

Identify how objects interact and establish their lifetime dependencies.

```mermaid
classDiagram
    direction LR
    class Association {
        Independent lifetimes
        A -- B
    }
    class Aggregation {
        Part-Whole (Weak)
        Parent o-- Child
    }
    class Composition {
        Part-Whole (Strong)
        Parent *-- Child
    }
    class Inheritance {
        IS-A relationship
        Parent <|-- Child
    }
```

### 🤝 Relationship Rules of Thumb

#### 1. Association
* **Check:** Do both objects exist independently? Do they simply interact temporarily?
* **Example:** `Customer` ↔ `Order`. A Customer can exist without an Order, and an Order can exist (as a record) even if the Customer profile is deactivated.

#### 2. Aggregation (Weak Ownership)
* **Check:** Is there a Part-Whole relationship where the child can outlive the parent?
* **Example:** `Library` ↔ `Book`. If a library branch closes, the physical books are transferred elsewhere; they are not destroyed.

#### 3. Composition (Strong Ownership)
* **Check:** If the parent object is deleted, are the child objects deleted with it?
* **Example:** `Order` ↔ `OrderItem`. An `OrderItem` has no meaning or existence outside of its parent `Order`.

#### 4. Inheritance (IS-A)
* **Check:** Does it pass the `IS-A` relationship test?
* **Example:** `Car` is a `Vehicle` (Valid ✅). `Book` is a `Borrow` (Invalid ❌ — a book is a physical entity, borrowing is a transaction/relationship).

---

## ⚡ Step 5: Behaviors & Method Definition

Turn requirements into **verbs** that map to class methods.

* **Trigger Actions:** Identify what starts a flow (e.g., `borrowBook()`, `parkVehicle()`, `withdrawCash()`).
* **Input/Output Mapping:** Ensure methods accept domain objects rather than raw primitives where possible (e.g., `parkVehicle(Vehicle v)` instead of `parkVehicle(String licensePlate, String vehicleType)`).

---

## 🏛️ Step 6: SOLID Check

Run a quick mental audit of your class designs before writing code:

* **SRP (Single Responsibility):** Does this class do one thing? If it manages both database queries and business logic, split it.
* **OCP (Open-Closed):** If the interviewer asks for a new type/strategy (e.g., `VIPDiscount`), can we add it by creating a new class, or do we have to modify an existing class?
* **LSP (Liskov Substitution):** Can we swap a base class reference with any subclass (e.g., replacing `Vehicle` with `Truck`) without breaking the program?
* **ISP (Interface Segregation):** Are subclasses forced to implement methods they don't need? Split large interfaces into focused ones (e.g., `IDispense` and `IPrint`).
* **DIP (Dependency Inversion):** Are high-level systems depending on low-level database libraries? Introduce an interface adapter layer.

---

## 🎨 Step 7: Design Pattern Selection

Identify patterns to handle complex configurations, algorithm variations, and state changes.

| Pattern | Problem It Solves | Standard LLD Application |
| :--- | :--- | :--- |
| **Strategy** | Multiple algorithms or pricing policies that change dynamically. | `PaymentMethod` (UPI/Card), `FeeCalculation` (Flat/Hourly) |
| **Factory** | Creation logic is complex, or object types vary dynamically. | Creating different `Vehicle`, `User`, or `Transaction` instances |
| **Observer** | One event must trigger updates across multiple independent systems. | Notifying `NotificationService`, `Billing`, and `Inventory` on `OrderPlaced` |
| **State** | Class behavior changes fundamentally based on its internal state. | `ATM` operations (*Idle*, *CardInserted*, *HasPin*, *Dispensing*) |
| **Chain of Responsibility** | A request needs to be processed by a sequence of handlers. | Cash dispensing (bills division), loggers, validation gates |
| **Builder** | Creating complex objects with many optional parameters. | Building a custom `UserProfile`, `CarConfiguration`, or `MealOrder` |
| **Adapter** | Integrating incompatible interfaces (e.g., third-party APIs). | Connecting a unified `PaymentGateway` to Stripe/PayPal APIs |
| **Singleton** | Enforcing a single global instance for coordinated resources. | `ConfigurationManager`, `DatabaseConnectionPool`, `HardwareDrivers` |

---

## ⚠️ Top Mistakes to Avoid in LLD Interviews

> [!WARNING]
> **1. The "God Class" Anti-Pattern**
> Creating a single controller class (e.g., `LibraryController` or `ParkingLotManager`) that does all the work while other classes are just dumb data holders. Distribute behaviors.

> [!WARNING]
> **2. Hardcoding Strings and If-Else Chains**
> Checking object types using strings (e.g., `if (type == "CAR")`). Replace string checks with polymorphism or enums.

> [!WARNING]
> **3. Skipping Design Patterns**
> Forgetting to apply patterns like **State** or **Strategy** when handling state machines or varying behaviors. Interviewers actively look for these.

> [!WARNING]
> **4. Lack of Exception Handling & Concurrency Awareness**
> Writing code that assumes perfect inputs and single-threaded execution. Address edge cases, throw exceptions, and mention lock boundaries (e.g., double-booking preventions).
