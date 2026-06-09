# Day 18 - UML, Requirement Analysis & LLD Design Thinking

## What I worked on
- Transitioned from pure OOP/SOLID/Design Pattern theory to **solving real Low-Level Design (LLD) interview problems**.
- Learned the systematic **LLD Interview Framework** — a step-by-step methodology to approach any design problem.
- Understood how to gather requirements, identify entities, assign responsibilities, model relationships, and think in UML.
- Studied common **LLD Interview mistakes** and how to avoid them.

---

## Why Day 18 is different from previous days

Days 1–17 were about **learning tools** (OOP, SOLID, Factory, Strategy, Observer, Builder, Adapter, etc.).

Day 18 is about learning **how to use those tools together** to solve real design problems.

In LLD interviews, you are given a problem statement like:
> *"Design a Parking Lot."*
> *"Design a Library Management System."*
> *"Design a Food Delivery App like Swiggy."*

The **worst thing you can do** is immediately open your text editor and start writing code. Interviewers are specifically watching to see if you think before you code.

Day 18 teaches you that thinking framework.

---

## The LLD Interview Framework

Every LLD problem, no matter how complex, should be solved by following the same structured sequence of steps:

| Step | Action |
|------|--------|
| 1 | Gather Requirements |
| 2 | Identify Entities |
| 3 | Assign Responsibilities |
| 4 | Identify Relationships |
| 5 | Identify Behaviors (Methods) |
| 6 | Mental UML Modelling |
| 7 | Apply SOLID Principles |
| 8 | Apply Design Patterns (only if needed) |
| 9 | Write Code |

Think of this like an architect designing a building. They don't start laying bricks the moment a client walks in. They first understand what the client needs, sketch blueprints, plan wiring and plumbing, then start construction.

You are the architect. The code is the bricks.

---

## Step 1: Requirement Gathering

### What it means
Before designing a system, you must understand **what the system is supposed to do**. This seems obvious, but most candidates skip this entirely and make incorrect assumptions.

In an interview, you are expected to **ask clarifying questions** before designing. This shows maturity and experience.

### How to do it
Read the problem statement carefully. Extract functional requirements (what the system does) and optionally note constraints (scale, edge cases, etc.).

### Example: Library Management System
The interviewer says: *"Design a Library Management System."*

You should ask:
- Can a user borrow **multiple books** at once?
- Can a single book have **multiple physical copies**?
- Are **reservations** (pre-booking unavailable books) supported?
- Is there a **fine system** for overdue books?
- Are **librarians** users too, with admin roles?
- Do we need **search functionality**?

Each question adds a requirement. Each requirement drives a class, method, or relationship in the design.

### Why it matters
> "Bad requirements lead to bad design."

If you assume users can only borrow one book at a time but they can actually borrow five, your entire `BorrowRecord` class and its logic will be wrong. Requirements come first — always.

---

## Step 2: Entity Identification

### What it means
Once you have your requirements, look for the **nouns** in the problem statement and requirements list. Every important noun is usually a **class** (an Entity).

Think of it as: *"What are the things that exist in this system?"*

### How to do it
Scan the requirements and underline every significant noun. Map each one to a class.

### Example: Food Delivery System
Requirements:
- A **Customer** places an **Order**.
- A **Restaurant** accepts the order and prepares the **Food**.
- A **Delivery Partner** picks up the order and delivers it.
- A **Payment** is processed after the order is placed.
- **Notifications** are sent to the customer at each stage.

Entities (Classes) identified:
- `Customer`
- `Restaurant`
- `Order`
- `FoodItem` / `MenuItem`
- `DeliveryPartner`
- `Payment`
- `Notification`

Each of these becomes a **class** in your design.

### Pro Tip
Don't confuse entities with attributes. "Customer Name" is **not** an entity — it's an attribute (data field) of the `Customer` entity.

---

## Step 3: Responsibility Assignment

### What it means
After identifying entities, you must decide **what each entity is responsible for**. This is directly tied to the **Single Responsibility Principle (SRP)** from SOLID.

The core question to ask yourself for each class is:
> *"What is the one thing this class knows and does?"*

### Why it matters
If a class does too many things, it becomes a **God Class** — a single bloated class that controls everything. God Classes are the most common LLD anti-pattern and are nearly impossible to maintain.

### Example: Food Delivery System

| Entity | Responsibilities |
|---|---|
| `Customer` | Browse restaurants, place orders, track order status |
| `Restaurant` | Accept/reject orders, manage menu, update order status |
| `DeliveryPartner` | Accept delivery request, pick up order, mark delivery complete |
| `Order` | Hold order details (items, quantities, timestamps, status) |
| `Payment` | Process payment, record payment status, handle failures |
| `Notification` | Send SMS/email/push notifications to the right user |

Notice that `Payment` does **not** send notifications. `Notification` does **not** process money. Each class has a clear, narrow, focused job.

---

## Step 4: Identifying Relationships

### What it means
Entities don't exist in isolation. They are connected to each other. You must model **how** each entity relates to others.

There are four key types of relationships in OOP design:

---

### 1. Association (Uses-A)
- The **weakest** relationship.
- One class **uses** or **knows about** another, but they have **independent lifetimes**. Neither owns the other.
- Represented as a simple arrow in UML.

**Example:** `Customer` ↔ `Order`
- A customer places orders, and an order belongs to a customer.
- But if you delete a customer's account, the historical order data may still exist in the database for records.
- They are linked but independently alive.

**In code:** A class holds a reference or pointer to another class.

---

### 2. Aggregation (Has-A, Weak Ownership)
- A **Whole-Part** relationship where the **part can exist without the whole**.
- The parent "has" the child, but doesn't exclusively own it.

**Example:** `Restaurant` ↔ `Menu`
- A restaurant has a menu.
- But the *concept* of a menu (the list of dishes and prices) can exist independently — it could be printed and posted outside, or exported to a food aggregator app.
- If the restaurant closes down, the menu items don't cease to exist.

**In code:** The parent stores a reference to the child, but does not create or destroy it.

---

### 3. Composition (Has-A, Strong Ownership)
- The **strongest** form of Whole-Part relationship.
- The child **cannot exist** without the parent. The parent owns and controls the child's lifecycle.

**Example:** `Order` ↔ `OrderItem`
- An `OrderItem` (e.g., "2x Paneer Burger") is part of an `Order`.
- If the order is cancelled and deleted, the order items for that order are also deleted. An `OrderItem` has **no meaning** outside of its parent `Order`.

**In code:** The parent creates the child object (usually in the constructor or a method) and destroys it when it is destroyed.

---

### 4. Inheritance (Is-A)
- A child class **is a type of** the parent class.
- It inherits properties and behaviors from the parent and may override or extend them.

**Example:** `Payment` hierarchy
```
Payment  (abstract base)
├── UPIPayment
├── CardPayment
└── WalletPayment
```
- A `UPIPayment` *is a* `Payment`. A `CardPayment` *is a* `Payment`.
- All share the base behavior (e.g., `processPayment()`) but implement it differently.

**In code:** `class UPIPayment : public Payment { ... };`

---

### Quick Summary of Relationships

| Relationship | Type | Lifetime | Example |
|---|---|---|---|
| Association | Uses-A | Independent | Customer ↔ Order |
| Aggregation | Has-A (weak) | Part survives whole | Restaurant ↔ Menu |
| Composition | Has-A (strong) | Part dies with whole | Order ↔ OrderItem |
| Inheritance | Is-A | Subtype | CardPayment → Payment |

---

## Step 5: Identify Behaviors (Methods)

### What it means
After entities and relationships, look for the **verbs** in the requirements. Every action verb is a potential **method** on one of your classes.

### Example: Library Management System

Requirements say:
- A user can **borrow** a book.
- A user can **return** a book.
- A user can **search** for a book by title or author.
- A user can **reserve** a book that is currently borrowed.

These map directly to methods:

```cpp
class Library {
public:
    void borrowBook(User& user, Book& book);
    void returnBook(User& user, Book& book);
    vector<Book> searchBook(string query);
    void reserveBook(User& user, Book& book);
};
```

Assign each method to the class **most responsible** for that action.

---

## Step 6: Mental UML

### What it means
UML (Unified Modeling Language) is a visual way to represent your design using class diagrams, sequence diagrams, etc. In interviews, you won't have drawing software, but you are expected to have **Mental UML** — the ability to reason about your design relationships without drawing them.

### Three questions for Mental UML

| Question | What it uncovers |
|---|---|
| **Who owns whom?** | Composition vs Aggregation |
| **Who talks to whom?** | Association, method calls |
| **Who creates whom?** | Factory Pattern opportunities |

### Example Mental UML for Food Delivery

```
Customer ──places──> Order ──contains──> OrderItem (Composition)
Order ──triggers──> Payment (Association)
Order ──triggers──> Notification (Association)
Restaurant ──has──> Menu (Aggregation)
DeliveryPartner ──assigned to──> Order (Association)
Payment <|── UPIPayment (Inheritance)
Payment <|── CardPayment (Inheritance)
```

You can sketch this on paper in an interview. You don't need polished diagrams — the *thinking* is what the interviewer wants to see.

---

## Common LLD Interview Mistakes

### ❌ Mistake 1: Starting to write code immediately
The single most common mistake. Candidates hear the problem and immediately start typing class definitions.

**The fix:** Always say out loud: *"Let me first gather requirements and identify entities before writing code."* This alone signals to the interviewer that you think like an engineer, not a coder.

---

### ❌ Mistake 2: Missing key entities
Candidates identify the obvious entities (`Customer`, `Order`) but miss supporting entities like `Notification`, `Review`, or `Address`.

**The fix:** Slow down during the requirement phase. Every noun in the requirements deserves consideration as a potential entity.

---

### ❌ Mistake 3: Creating God Classes
Putting everything into one massive class (e.g., an `OrderManager` that also handles payment, sends notifications, manages delivery tracking, and updates inventory).

**The fix:** Apply SRP aggressively. If a class is responsible for more than one "thing", split it. Ask: *"What is the ONE thing this class does?"*

**Bad:**
```cpp
class OrderManager {
    void processPayment();     // belongs to Payment
    void sendNotification();   // belongs to Notification
    void assignDelivery();     // belongs to DeliveryService
    void updateInventory();    // belongs to Inventory
};
```

**Good:** Each of those responsibilities lives in its own dedicated class.

---

### ❌ Mistake 4: Ignoring relationships
Treating all entity connections as simple "association" without thinking about lifecycle and ownership.

**The fix:** For each pair of related entities, explicitly ask: *"If the parent is deleted, does the child make sense independently?"* — This tells you if it is Aggregation or Composition.

---

### ❌ Mistake 5: Forcing design patterns everywhere
Trying to use Observer, Factory, Strategy, Builder, etc. in every solution even where they are not needed.

**The fix:** Remember — **patterns are solutions to recurring problems, not goals in themselves**. Only introduce a pattern when you can clearly articulate the problem it solves.

---

## The Five Questions to Ask for Every LLD Problem

Before writing a single line of code, answer all five of these:

1. **What are the requirements?**
   *(What should the system do? What are the constraints?)*

2. **What are the entities?**
   *(What are the "things" in this system? Look for nouns.)*

3. **What are the responsibilities?**
   *(What is each entity's single job? Apply SRP.)*

4. **What are the relationships?**
   *(Association, Aggregation, Composition, or Inheritance? Who owns whom?)*

5. **Which SOLID principles and design patterns can help?**
   *(Is there a payment strategy switch → Strategy Pattern? Multiple object types to create → Factory Pattern?)*

---

## The Design-First Mindset: Key Takeaway

LLD interviews are **not a coding test**. They are a **thinking test**.

The interviewer wants to see that you can reason about systems the same way senior engineers do. The expected sequence is always:

```
Requirements  →  Entities  →  Responsibilities  →  Relationships  →  Design  →  Code
```

| Phase | Output |
|---|---|
| Requirements | A list of what the system must do |
| Entities | A list of classes |
| Responsibilities | Methods and data for each class |
| Relationships | How classes connect (Composition, Inheritance, etc.) |
| Design | Interfaces, abstract classes, applied SOLID and patterns |
| Code | The final, clean C++ implementation |

> [!IMPORTANT]
> This framework will be used for **every design problem from Day 19 onwards**. Every solution will begin with requirements, entities, and relationships before a single line of code is written.

---

## Summary
Day 18 is the **bridge** between theory and practice. It provides a repeatable, structured methodology — the LLD Interview Framework — for approaching any design problem. The core insight is that great Low-Level Design starts with disciplined **thinking and communication**, not with typing. Entities, responsibilities, and relationships are the raw material; SOLID principles and design patterns are the refining tools; and code is only the final output.
