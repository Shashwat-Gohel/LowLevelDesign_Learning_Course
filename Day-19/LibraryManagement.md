# Day 19 — LLD Design Thinking & Interview Framework

## Overview

This document covers the systematic **LLD design process** that applies to **every** system design problem. Rather than focusing on one specific system, we learn the **universal thought process** that ensures strong interviews regardless of the domain.

## Key Philosophy

**The thought process matters far more than the final code.**

The complete sequence:

```
Requirements  Entities  Responsibilities  Relationships  Design  Code
```

This is the **roadmap** for every LLD interview.

---

## What Interviewers Actually Evaluate

### Common Misconceptions

Candidates often think interviewers assess:

- Syntax perfection
- Language-specific knowledge
- Number of classes/methods

### Reality (What You're Actually Judged On)

1. **Requirement Analysis** — Do you ask clarifying questions?
2. **Design Thinking** — Can you break down complex problems?
3. **Entity Identification** — Did you identify the right domain objects?
4. **Responsibility Assignment** — Does each class have one job?
5. **Relationship Modeling** — Do you understand Association/Aggregation/Composition?
6. **SOLID Principles** — Do you apply them intentionally, not blindly?
7. **Extensibility** — Can your design evolve without breaking?

**Code quality comes last.**

---

## The Universal LLD Process

Follow this **exact sequence** for every problem. This is your interview roadmap.

### Step 1: Requirement Gathering (Ask Questions!)

**Never write code first.** Clarify scope before design.

#### Example: "Design a Library Management System"

Good candidate asks:

- Can users reserve books that are unavailable?
- Can a book have multiple physical copies?
- Can a member borrow multiple books at once?
- Who manages the library (librarians or admins)?
- Is there a fine/penalty system?
- What happens when a reservation expires?
- Can books be returned early?
- Are there different member types (student, faculty, premium)?

**Why?** Bad assumptions lead to redesigns mid-interview.

---

### Step 2: Entity Identification (Find the Nouns)

Extract domain objects by looking at requirements:

**Example Requirements:**

- Users **borrow books**
- Librarians **manage** books
- Books can be **reserved**
- Members pay **fines** when overdue

**Extracted Entities:**

```
User (base)
├── Member
└── Librarian
Book
BookCopy
BorrowRecord
Reservation
Library
Fine
```

**Why BookCopy separate from Book?**

- **Book** = logical entity (title, author, ISBN — shared by all copies)
- **BookCopy** = physical instance (copy #1, copy #2, with status, location, etc.)

This is a critical distinction frequently tested.

---

### Step 3: Responsibility Assignment (SRP)

### Step 3: Responsibility Assignment (SRP)

Ask: **"Who should do what?"** Each class gets exactly one responsibility.

#### Good vs Bad Examples

**Incorrect:** **Bad:** Order class handles payment, delivery, notifications, tracking, inventory. (God Class)

**Correct:** **Good:** Break into OrderService, PaymentService, DeliveryService, NotificationService.

#### Library System Responsibilities

| Class        | Responsibility                       | NOT Responsible For                |
| ------------ | ------------------------------------ | ---------------------------------- |
| Book         | Store metadata (title, author, ISBN) | Borrowing, searching, availability |
| BookCopy     | Track physical copy status, location | Creating books, managing members   |
| Member       | Borrow, return, reserve              | Adding books, managing library     |
| Librarian    | Add/remove books, manage inventory   | Borrowing books directly           |
| Library      | Search books, find copies            | Individual transaction details     |
| BorrowRecord | Track dates (borrow, due, return)    | Payment, penalties                 |

---

### Step 4: Relationship Modeling (Crucial!)

This is **heavily tested** in interviews. Know the differences.

#### Association (Weakest Bond)

```
Member  Book
```

- Member borrows books
- Both can exist independently
- No ownership
- Example: A member can exist without borrowing; a book exists without being borrowed

**When to use:** Transient, flexible relationships.

---

#### Aggregation (Weak Whole-Part)

```
Library ⊕ Books
```

- Library contains books
- If library is deleted, books still exist
- Ownership is logical, not physical
- Example: Book exists before library; can be reassigned to another library

**When to use:** Whole depends on parts, but parts can outlive the whole.

---

#### Composition (Strong Whole-Part)

```
Book ● BookCopy
```

- BookCopy cannot meaningfully exist without its Book
- If Book is deleted, all copies are deleted
- Lifecycle dependency
- Example: A copy makes no sense if the book definition is gone

**When to use:** Strong lifecycle dependency; parts are exclusive to the whole.

---

#### Inheritance (IS-A Test)

```
User
├── Member (IS-A User)
└── Librarian (IS-A User)
```

**Test:** Is X a type of Y?

- Is Member a User?  Yes **Valid:**
- Is BorrowRecord a Book?  No **Invalid:**

**Key Rule:** Use inheritance only when the IS-A test passes.

---

## Common Interview Mistakes & How to Avoid Them

### Mistake 1: Coding Before Design

**Incorrect:** **Wrong sequence:** Code  Design  Refactor

**Correct:** **Correct sequence:** Requirements  Entities  Responsibilities  Relationships  Design  Code

**Interview Tip:** Spend 5–10 minutes on design, then code.

---

### Mistake 2: Forgetting BookCopy

**Incorrect:** **Bad:** Book class with `List<copies>`

**Correct:** **Good:** Separate BookCopy class with status, location, barcode

**Why?** Different copies have different states (borrowed, available, lost). Mixing this into Book violates SRP.

---

### Mistake 3: Wrong Relationships

**Incorrect:** **Bad:** Reservation IS-A Book (inheritance)

**Correct:** **Good:** Reservation REFERENCES Book (association)

---

### Mistake 4: Missing Service/Manager Classes

**Incorrect:** **Bad:** Direct Book.borrow() method

**Correct:** **Good:** LibraryService.borrowBook(member, bookCopy) with validation

**Why?** Centralizes business logic, enables validation, supports extensibility.

---

## Relationship Comparison (Visual)

```mermaid
graph TB
    A["Association<br/>(Weak)"] -->|Member borrows Book| B["Both exist<br/>independently"]
    C["Aggregation<br/>(Weak Ownership)"] -->|Library contains Books| D["Parts survive<br/>without whole"]
    E["Composition<br/>(Strong Ownership)"] -->|Book owns BookCopy| F["Parts die<br/>with whole"]
    G["Inheritance<br/>(IS-A)"] -->|Member IS-A User| H["Subtype replaces<br/>parent in contracts"]
```

---

## Interview Checklist

When approaching any LLD problem:

- [ ] Ask clarifying questions (scope, constraints, edge cases)
- [ ] Identify 5–8 core entities
- [ ] Assign one primary responsibility per class
- [ ] Model relationships correctly (Association vs Aggregation vs Composition)
- [ ] Apply at least one SOLID principle intentionally
- [ ] Mention 1–2 relevant design patterns
- [ ] Discuss 2–3 extensibility points
- [ ] Walk through a core use-case (sequence diagram)

---

## Next Steps

**This framework is universal.** Once you master it, you can tackle any LLD problem in an interview.

The [libraryManagementSystem_solution.md](libraryManagementSystem_solution.md) file demonstrates how to apply this framework to a complete system design.

Many students only create:

Book

This fails to represent:

Harry Potter
Copy 1
Copy 2
Copy 3

Always model copies separately.

---

## Mistake 3

Book Handles Borrowing

Example:

Book.borrow()

Not ideal.

Borrowing belongs to:

- Member
- BorrowRecord
- Library Services

---

## Mistake 4

Incorrect Relationships

Many students confuse:

Aggregation
Composition

Remember:

Composition = Strong Ownership

Aggregation = Weak Ownership

---

# SOLID Principles Applied

## SRP

Book stores book information.

Member handles member actions.

BorrowRecord tracks borrowing.

---

## OCP

Future support:

- EBook
- Magazine
- AudioBook

should be added without modifying existing classes.

---

## LSP

Book, EBook, Magazine should all behave as LibraryItems.

---

## ISP

Large interfaces should be split if system grows.

---

## DIP

Services should depend on abstractions.

Not concrete implementations.

---

# Design Patterns Potentially Useful

Observer Pattern

Use Case:

Notify members when reserved books become available.

---

Factory Pattern

Use Case:

Create different types of library items.

---

Strategy Pattern

Possible Use Case:

Different fine calculation policies.

---

# Key Interview Takeaway

A strong LLD candidate does NOT immediately start coding.

A strong LLD candidate first answers:

1. What are the requirements?
2. What are the entities?
3. What are the responsibilities?
4. What are the relationships?
5. How should the system evolve?

Only then does coding begin.

This framework will be reused in every major LLD problem going forward.
