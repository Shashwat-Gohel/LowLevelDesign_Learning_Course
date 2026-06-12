# Library Management System — Complete LLD Interview Solution

## Summary

This is a **production-ready LLD design** for a Library Management System. It follows the complete interview framework from [LibraryManagement.md](LibraryManagement.md): from requirements to entities, responsibilities, relationships, and design patterns.

## Problem Statement

Design a Library Management System for a medium-sized library with the following capabilities:

**Members can:**

- Search and browse available books
- Borrow and return books
- Reserve books when unavailable
- View borrowing history

**Librarians can:**

- Add and remove books from inventory
- Update book metadata
- Manage inventory and locations
- View member accounts

**System must:**

- Track book availability
- Enforce borrowing limits and due dates
- Manage reservations fairly (FIFO)
- Handle fines for overdue returns

---

## Assumptions

- Single-library deployment (no multi-branch support yet)
- Members can borrow up to 5 books at a time
- Default borrow duration: 14 days
- Fines: $0.50 per day overdue
- Reservations expire after 7 days if not claimed
- No pre-payment or deposits required
- Books cannot be reserved if available copies exist

---

## Requirements Analysis

### Functional Requirements

| Actor         | Use Case                                       |
| ------------- | ---------------------------------------------- |
| **Member**    | Search books by title, author, or ISBN         |
|               | View available copies                          |
|               | Borrow a book (if available)                   |
|               | Return a borrowed book                         |
|               | Reserve a book (if unavailable)                |
|               | View borrowing history                         |
|               | View current fines                             |
| **Librarian** | Add book metadata                              |
|               | Remove books from system                       |
|               | Update book information                        |
|               | Register new members                           |
|               | View all borrowing records                     |
| **System**    | Calculate fines automatically                  |
|               | Notify members when reserved book is available |
|               | Enforce borrowing limits                       |
|               | Track inventory                                |

### Non-Functional Requirements

- Search queries should complete in < 100ms
- Notification delivery within 5 minutes
- System availability: 99.5% uptime
- Support for eventual consistency in reservation notifications

---

## Domain Model & Entities

```mermaid
classDiagram
    class User {
        -String id
        -String name
        -String email
        -String phone
    }

    class Member {
        -int borrowLimit
        -List~BorrowRecord~ borrowHistory
        +borrowBook(BookCopy) bool
        +returnBook(BookCopy) void
        +reserveBook(Book) void
        +viewBorrowHistory() List
        +getOutstandingFines() double
    }

    class Librarian {
        -String employeeId
        +addBook(Book) void
        +removeBook(Book) void
        +updateBook(Book) void
        +registerMember(Member) void
        +viewAllBorrowRecords() List
    }

    class Book {
        -String isbn
        -String title
        -String author
        -String genre
        -int publishYear
        -double price
        +getAvailableCopies() int
    }

    class BookCopy {
        -String copyId
        -String status
        -String location
        -String barcode
        -Date addedDate
        +isAvailable() bool
        +markBorrowed() void
        +markAvailable() void
    }

    class BorrowRecord {
        -String recordId
        -Member member
        -BookCopy copy
        -Date borrowDate
        -Date dueDate
        -Date returnDate
        -double fine
        +calculateFine() double
        +isOverdue() bool
    }

    class Reservation {
        -String reservationId
        -Member member
        -Book book
        -Date reservationDate
        -Date expiryDate
        -int queuePosition
        +isExpired() bool
        +notifyMember() void
    }

    class Library {
        -List~Book~ books
        -List~BookCopy~ copies
        -List~Member~ members
        -List~BorrowRecord~ records
        -List~Reservation~ reservations
        +searchBooks(query) List~Book~
        +findAvailableCopy(Book) BookCopy
        +processReturn(BorrowRecord) void
    }

    User <|-- Member
    User <|-- Librarian
    Member --> BorrowRecord
    Member --> Reservation
    Book *-- BookCopy
    Book --> Reservation
    BookCopy --> BorrowRecord
    Library o-- Book
    Library o-- Member
```

### Entity Responsibilities

| Entity           | Primary Responsibility                          | Collaborators                  |
| ---------------- | ----------------------------------------------- | ------------------------------ |
| **User**         | Store user identity (base class)                | —                              |
| **Member**       | Manage member actions (borrow, return, reserve) | Library, BookCopy, Reservation |
| **Librarian**    | Manage library inventory                        | Library, Book                  |
| **Book**         | Represent logical book (metadata)               | BookCopy                       |
| **BookCopy**     | Track individual physical copy status           | BorrowRecord, Book             |
| **BorrowRecord** | Track borrowing lifecycle                       | Member, BookCopy, Fine system  |
| **Reservation**  | Queue members for unavailable books             | Member, Book                   |
| **Library**      | Coordinate all operations (facade)              | All entities                   |

---

## Relationship Analysis

### Inheritance: User Hierarchy

```
User (abstract)
├── Member
└── Librarian
```

**Test:** Is Member a User? Yes. Is Librarian a User? Yes. **Valid:**

**Rationale:** Both are users with base identity but different roles/responsibilities.

---

### Composition: Book  BookCopy

```
Book ●─── BookCopy
(1 book    (0..*)
 owns)
```

- **Strong ownership:** BookCopy ceases to make sense if Book is deleted
- **Lifecycle:** Delete Book  all copies deleted
- **Example:** "Harry Potter" book deleted  Copy#1, Copy#2 all removed

---

### Aggregation: Library - Books & Members

```
Library ⊕─── Book
(Library  (0..*)
 contains
 but does
 not own)
```

- **Weak ownership:** Books exist before library; could be reassigned
- **Lifecycle:** Delete Library - Books still exist (in database)
- **Rationale:** Books are catalogued items; library is logical grouping

---

### Association: Member  Book

```
Member ─ Book
  (borrows,
   reserves)
```

- **Weak relationship:** Member exists without borrowing; Book exists without borrowers
- **Transient:** Relationship created/destroyed dynamically
- **Cardinality:** 1 Member  many Books, 1 Book  many Members

---

## Core Workflows

### Workflow 1: Borrow a Book

```mermaid
sequenceDiagram
    participant M as Member
    participant API as LibraryAPI
    participant LS as LibraryService
    participant BC as BookCopyRepo
    participant BR as BorrowRecordRepo
    participant N as NotificationService

    M->>API: POST /borrow?bookId=123
    API->>LS: borrowBook(member, bookId)
    LS->>BC: findAvailableCopy(bookId)
    alt Copy Available
        BC-->>LS: BookCopy found
        LS->>BR: createBorrowRecord(member, copy, 14 days)
        BR-->>LS: BorrowRecord created
        LS->>BC: markBorrowed()
        BC-->>LS: Updated
        LS->>N: publishEvent(bookBorrowed)
        LS-->>API: 200 OK
    else No Copies Available
        BC-->>LS: null
        LS-->>API: 409 No copies available
    else Borrow Limit Exceeded
        LS-->>API: 400 Borrow limit exceeded
    end
```

---

### Workflow 2: Return & Calculate Fine

```mermaid
sequenceDiagram
    participant M as Member
    participant API as LibraryAPI
    participant BR as BorrowRecordRepo
    participant F as FineCalculator
    participant BC as BookCopyRepo
    participant N as NotificationService

    M->>API: POST /return?recordId=xyz
    API->>BR: returnBook(recordId)
    BR->>F: calculateFine(dueDate, today)
    alt Overdue
        F-->>BR: fine = $5.50
        BR->>BR: updateFine($5.50)
    else On Time
        F-->>BR: fine = $0
    end
    BR->>BC: markAvailable()
    BC-->>BR: Updated
    BR->>N: publishEvent(bookReturned, fine)
    N->>N: notifyMember()
    BR-->>API: 200 OK
```

---

### Workflow 3: Reserve & Notify

```mermaid
sequenceDiagram
    participant M as Member
    participant API as LibraryAPI
    participant LS as LibraryService
    participant ResRepo as ReservationRepo
    participant Monitor as ReservationMonitor
    participant N as NotificationService

    M->>API: POST /reserve?bookId=123
    API->>LS: reserveBook(member, bookId)
    alt Copies Available
        LS-->>API: 400 Copies available; use borrow instead
    else Add to Queue
        LS->>ResRepo: createReservation(member, book)
        ResRepo-->>LS: Reservation created (position 3)
        LS-->>API: 201 Queued (position 3)
    end

    Note over Monitor: Background job
    Monitor->>ResRepo: checkExpiredReservations()
    Loop Every hour
        Monitor->>Monitor: remove expired (> 7 days)
    end

    Note over Monitor: When book is returned
    Monitor->>ResRepo: getNextReservation(bookId)
    ResRepo-->>Monitor: Reservation (member2)
    Monitor->>N: notifyMember(member2, "Your reserved book is ready")
    N->>N: sendEmail/SMS/Push
```

---

## SOLID Principles Applied

### Single Responsibility Principle (SRP)

Each class has one reason to change:

- `Book` — only when book metadata structure changes
- `Member` — only when member behavior/attributes change
- `BorrowRecord` — only when borrowing logic changes
- `FineCalculator` — only when fine rules change
- `NotificationService` — only when notification channels change

**Example (SRP Violation):**

```
**Incorrect:** OrderService
  - Process payment
  - Send notifications
  - Track delivery

**Correct:** Separated:
  - OrderService (orchestrator)
  - PaymentService
  - NotificationService
  - DeliveryService
```

---

### Open/Closed Principle (OCP)

Design is **open for extension, closed for modification.**

**Example:** Add new fine calculation policies without modifying BorrowRecord:

```
FineCalculationStrategy (interface)
├── DailyFineStrategy
├── NoFineForStudentStrategy
└── OverdueBlockingStrategy
```

---

### Liskov Substitution Principle (LSP)

Subtypes must be substitutable for base types:

```
User user = new Member(...);  // **Valid:** Valid
user.someUserMethod();         // Works correctly
```

---

### Interface Segregation Principle (ISP)

No class should depend on interfaces it doesn't use:

```
**Incorrect:** UserOperations (interface)
  - borrowBook()
  - addBook()          // Librarian only
  - returnBook()

**Correct:** Separated:
  interface MemberOperations { borrowBook(); returnBook(); }
  interface LibrarianOperations { addBook(); removeBook(); }
```

---

### Dependency Inversion Principle (DIP)

Depend on abstractions, not concretions:

```
**Incorrect:** Bad:
  Member depends on BorrowRecordDAO (concrete)

**Correct:** Good:
  Member depends on IBorrowRecordRepository (interface)
  IoC container injects actual implementation
```

---

## Design Patterns Used

### 1. Strategy Pattern: Fine Calculation

```
FineCalculationStrategy (interface)
  +calculateFine(dueDate, returnDate): double

DailyFineStrategy (concrete)
  +calculateFine(...): double  // $0.50/day

BlockingFineStrategy (concrete)
  +calculateFine(...): double  // $0/day but block account

PremiumMemberStrategy (concrete)
  +calculateFine(...): double  // $0 for premium members
```

**Why:** Different fine policies can be swapped at runtime without modifying BorrowRecord.

---

### 2. Observer Pattern: Reservation Notifications

```
BorrowRecordObservable
  +addObserver(ReservationObserver)
  +notifyObservers()

ReservationNotifier (observer)
  +update(bookReturned): void
    - Get next reservation
    - Send notification

ReservationExpirer (observer)
  +update(timeElapsed): void
    - Check expiry
    - Clean up expired
```

**Why:** Multiple systems react to book return event without tight coupling.

---

### 3. Factory Pattern: Create Entities

```
BorrowRecordFactory
  +createBorrowRecord(member, copy): BorrowRecord
    - Validates borrow limit
    - Calculates due date
    - Sets default status

ReservationFactory
  +createReservation(member, book): Reservation
    - Gets queue position
    - Sets expiry date
    - Initializes status
```

**Why:** Centralized creation logic; easy to add validations or side effects.

---

### 4. Facade Pattern: LibraryService

```
LibraryService (facade)
  +searchBooks(query): List~Book~
  +borrowBook(member, bookId): bool
  +returnBook(recordId): BorrowRecord
  +reserveBook(member, bookId): void
  +viewMyBorrowHistory(memberId): List
```

**Why:** Complex interactions between entities hidden behind simple API.

---

## Failure Scenarios & Handling

| Scenario                                 | Handling                                              |
| ---------------------------------------- | ----------------------------------------------------- |
| Member exceeds borrow limit              | Reject request; show current count and limit          |
| Book copy not found                      | Return 404; suggest reservation                       |
| Reservation expired (> 7 days)           | Delete from queue; notify member                      |
| Fine calculation fails                   | Log error; mark record as "FINE_PENDING"; retry async |
| Notification delivery fails              | Retry with exponential backoff (3 times)              |
| Member account locked (too many overdue) | Prevent borrowing; show unlock date                   |

---

## Extensibility Points

### 1. Different User Types

Add new user types without changing existing code:

```
User
├── Member
├── Librarian
├── Student (future)
└── Faculty (future)
```

---

### 2. Digital Resources

Extend Book to support digital items:

```
LibraryItem (abstract)
├── Book
├── EBook (future)
├── Audiobook (future)
└── Magazine (future)
```

---

### 3. Multi-Branch Libraries

Add location management:

```
Library
├── Branch 1 (NYC)
├── Branch 2 (Boston)
└── Branch 3 (Chicago)
```

---

### 4. Ratings & Reviews

Track member feedback:

```
Book
├── ...
└── List~Review~
    - memberId
    - rating (1-5)
    - comment
```

---

### 5. Recommendation System

Suggest books based on borrowing history:

```
RecommendationService
  +getRecommendations(member): List~Book~
    - Analyze borrowing history
    - Find similar books
    - Rank by popularity
```

---

## Key Implementation Notes

- **Use transactions** for borrow/return to ensure atomicity
- **Cache popular books** search results (Redis/Memcached)
- **Async tasks** for notification delivery and fine calculation
- **Event sourcing** for borrowing history (audit trail)
- **Database indexes** on isbn, member_id, copy_id for fast lookups

---

## Interview Tips for Presentation

1. **Start with clarifying questions:**
   - Borrow limit?
   - Fine calculation rules?
   - Reservation expiry?

2. **Present the class diagram first,** then walk through relationships

3. **Explain one workflow end-to-end** (e.g., Borrow a Book)

4. **Point out 2–3 SOLID principles** with concrete examples

5. **Discuss extensibility:** "To add EBooks, I would introduce..."

6. **Handle questions confidently:**
   - "Why separate BookCopy from Book?"
   - "How would you handle lost books?"
   - "Can you support library fines without blocking borrowing?"

---

This design is **production-ready** and demonstrates enterprise-level thinking for an SDE-1/SDE-2 interview.
