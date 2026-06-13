# Day 29 - Universal LLD Interview Framework

---

## Goal of Day 29

The goal is not to learn another system. The goal is to learn a framework that lets you solve any Low-Level Design problem confidently during an interview.

Every system you have practiced — Parking Lot, ATM, Movie Booking, Hotel, Cab Booking, Splitwise, E-Commerce — was solved using the same 8-step thought process. This day documents that process so you can apply it to any new problem you see in an interview.

---

## The 8-Step Universal LLD Framework

When the interviewer says "Design XYZ System", follow these steps in order.

---

## Step 1 — Clarify Requirements

Never jump directly into classes. The first 2-3 minutes should be spent asking questions.

Ask:
- What features should the system support?
- Are there any assumptions I should make?
- Are there any constraints (scale, users, storage)?
- What operations are allowed (cancel, modify, search)?

This shows the interviewer that you think before you code, which is exactly what they want to see.

**Example — Food Delivery System:**

Ask: Can users cancel orders? Can restaurants reject orders? Is payment mandatory before delivery? Should delivery tracking be included?

The interviewer's answers define the scope. You design exactly what they confirm, nothing more.

---

## Step 2 — Entity Discovery

Identify all the nouns in the system. Use this five-category framework to make sure you miss nothing.

| Category | Question to ask | Examples |
|---|---|---|
| Actors | Who interacts with the system? | Customer, Driver, Admin |
| Business Objects | What are the core things being managed? | Order, Ride, Booking, Expense |
| Records | What historical data must be stored? | TransactionHistory, BookingHistory |
| Containers | What stores or manages other objects? | Theater → Screens, Hotel → Rooms |
| Services | What performs actions or calculations? | PaymentService, NotificationService |

Once you have this list, you have your class candidates.

---

## Step 3 — Assign Responsibilities (SRP Check)

For every entity, ask: why does this object exist? The answer is its responsibility.

**Good responsibility (SRP followed):**

```
Booking
→ Manage reservation information only.
```

**Bad responsibility (SRP violated):**

```
Booking
→ Create payment, notify users, update inventory,
  generate reports, send SMS...
```

One class should do one thing well. If you find yourself writing "and also" when describing a class, split it.

---

## Step 4 — Identify Relationships

Use this decision tree to classify every pair of classes:

| Question to ask | Result |
|---|---|
| Is A a type of B? (IS-A test) | Inheritance |
| If parent is destroyed, does child also die? | Composition |
| If parent is destroyed, can child survive? | Aggregation |
| Do they simply use or know each other? | Association |

**Quick cheat sheet:**

```
IS-A                        → Inheritance
Parent dies, child dies     → Composition    (Screen → Seats)
Parent dies, child survives → Aggregation    (Hotel → Reservations)
Uses-A / Knows-A            → Association    (Customer ↔ Order)
```

Common examples from systems you have built:

- Screen → Seats: Composition (seats have no meaning without a screen)
- Hotel → Reservations: Aggregation (a reservation record can exist even if hotel object is gone)
- Driver → Vehicle: Aggregation (vehicle can exist without the driver)
- Customer ↔ Order: Association (they know about each other but neither owns the other)
- Payment → CardPayment: Inheritance (CardPayment IS-A Payment)

---

## Step 5 — Find the Core Business Object

This is the most important insight. Every LLD system has one class that represents the actual business transaction. This class connects all other classes, holds the status enum, and drives the workflow.

| System | Core Business Object |
|---|---|
| Parking Lot | Ticket |
| ATM | Transaction |
| Movie Booking | Booking |
| Hotel | Reservation |
| Cab Booking | Ride |
| Splitwise | Expense |
| E-Commerce | Order |

Focus your design around this class. The interviewer's follow-up questions will almost always be about it.

---

## Step 6 — Define States

Every core business object has states. Interviewers frequently ask: "How do you track the status of a ride / order / booking?"

Always model states using an `enum class`. Never use raw strings like `"COMPLETED"` in your code.

**Ride states:**
```
REQUESTED → ACCEPTED → IN_PROGRESS → COMPLETED
                    ↘
                  CANCELLED
```

**Order states:**
```
PLACED → PAYMENT_CONFIRMED → SHIPPED → DELIVERED
       ↘
     CANCELLED
```

**Reservation states:**
```
CREATED → CONFIRMED → CHECKED_IN → CHECKED_OUT
        ↘
      CANCELLED
```

**C++ implementation:**
```cpp
enum class RideStatus {
    REQUESTED,
    ACCEPTED,
    IN_PROGRESS,
    COMPLETED,
    CANCELLED
};
```

---

## Step 7 — Identify Design Patterns

After the class structure is clear, ask which patterns apply. Use this trigger guide:

| Trigger question | Pattern to use |
|---|---|
| Do I have multiple algorithms for the same task? | Strategy Pattern |
| Do I need to create different object types without knowing which one upfront? | Factory Pattern |
| Should only one instance of this class exist? | Singleton Pattern |
| Does this object have many optional fields? | Builder Pattern |
| Am I wrapping a third-party or legacy API? | Adapter Pattern |

**Examples from systems you built:**

- FareStrategy (Normal, Surge, Night) → Strategy Pattern
- PaymentFactory ("CARD", "UPI", "WALLET") → Factory Pattern
- Inventory → Singleton Pattern
- UserProfile with optional fields → Builder Pattern
- Razorpay / Stripe wrapping → Adapter Pattern

---

## Step 8 — SOLID Check

Before wrapping up, do a quick pass through each SOLID principle:

| Principle | Question to ask yourself |
|---|---|
| SRP | Is every class doing exactly one job? |
| OCP | Can I add a new feature without editing existing classes? |
| LSP | Can I substitute a child class wherever the parent is expected? |
| ISP | Are my interfaces small and focused, not bloated? |
| DIP | Am I depending on abstractions (Payment*) not concrete types (CardPayment)? |

---

## Complete Interview Flow (One Page)

When the interviewer says "Design XYZ":

```
Step 1 — Clarify requirements. Ask 3-5 questions before touching a class.

Step 2 — Entity discovery.
          Actors, Business Objects, Records, Containers, Services.

Step 3 — Assign responsibilities. One class = one job.

Step 4 — Identify relationships.
          IS-A → Inheritance
          Dies with parent → Composition
          Survives parent → Aggregation
          Knows each other → Association

Step 5 — Find the core business object.
          This is the main class the interview revolves around.

Step 6 — Define states using an enum class.

Step 7 — Identify design patterns.
          Strategy, Factory, Singleton, Builder, Adapter.

Step 8 — SOLID check.
          SRP, OCP, LSP, ISP, DIP.
```

---

## Last-Minute Revision Summary

**Relationships quick test:**

```
Screen → Seats           (Composition — seats die with screen)
Hotel → Reservations     (Aggregation — reservations survive)
Payment → CardPayment    (Inheritance — IS-A)
Customer ↔ Order         (Association — they know each other)
```

**Pattern quick trigger:**

```
Multiple algorithms for same task  → Strategy
Create different object types      → Factory
Only one instance allowed          → Singleton
Many optional fields               → Builder
Wrapping third-party API           → Adapter
```

**Core business objects:**

```
Parking Lot → Ticket
ATM         → Transaction
Movie       → Booking
Hotel       → Reservation
Cab         → Ride
Splitwise   → Expense
E-Commerce  → Order
```

Follow this sequence consistently and you can approach any SDE-1 LLD interview question with a clear, structured answer.
