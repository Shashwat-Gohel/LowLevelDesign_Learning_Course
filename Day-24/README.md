# Day 24 - Movie Ticket Booking System (LLD Interview)

---

## Problem Statement

Design a Movie Ticket Booking System (similar to BookMyShow) where a customer can browse movies, select a show, pick seats, make a payment, and get a ticket.

---

## What this system needs to do (Requirements)

### Customer can:
- Browse available movies
- View shows for a movie at a theater
- Select seats for a show
- Book tickets
- Make payment
- Cancel a booking

### System must:
- Track seat availability per show
- Create a booking and generate a ticket
- Process payment (card, UPI, wallet)
- Send a notification after booking or cancellation

---

## How to identify entities (the classes you need)

Ask yourself: what are the real-world things in this problem?

| Entity | What it represents |
|---|---|
| Movie | A film with title, genre, duration, language, rating |
| Theater | A building with multiple screens at a location |
| Screen | A hall inside a theater, has seats |
| Show | One screening of a movie at a specific screen and time |
| Seat | A physical seat in a screen, has a type (normal/premium) |
| Customer | The person booking the ticket |
| Booking | The reservation record linking customer, show, and seats |
| Ticket | The confirmation document generated after a booking |
| Payment | The payment record for a booking |

---

## Relationships between classes

### Association (they know each other, but neither owns the other)
- Movie and Show: A movie can have many shows. A show is for one movie.
- Booking and Customer: A customer makes a booking. A booking belongs to one customer.
- Ticket and Booking: A ticket is created for a booking.

### Aggregation (parent can exist without the child)
- Theater has Screens: Screens can exist independently of a theater.
- Show has Bookings: Bookings can exist even if the show object is destroyed.

### Composition (child cannot exist without parent, tightly coupled)
- Screen has Seats: If the screen is gone, the seats are gone too.
- Show has a seat availability map: Tightly tied to that show.

### Inheritance (is-a relationship)
- Payment is the base class.
- CardPayment, UPIPayment, WalletPayment all extend Payment.
- This is the Strategy Pattern: swap payment method without changing booking logic.

---

## Design Patterns used and why

### Strategy Pattern (for Payment)

**Problem:** Booking system needs to support card, UPI, and wallet payments. If you write `if (type == "CARD")` inside booking code, adding a new payment method requires changing BookingService. That violates OCP.

**Solution:** Create a `Payment` abstract class with a pure virtual `processPayment()`. Each payment type is a separate class that implements it. BookingService only depends on the `Payment` interface.

```
Payment (abstract)
    |
    |--- CardPayment
    |--- UPIPayment
    |--- WalletPayment
```

### Factory Pattern (for creating Payment objects)

**Problem:** You don't want the caller to do `new CardPayment(...)` directly — that's a hard dependency.

**Solution:** A `PaymentFactory` takes a string like `"CARD"` or `"UPI"` and returns the right `Payment*` object. The caller never knows which concrete class was created.

---

## SOLID Principles — what they mean and where they apply here

### SRP (Single Responsibility Principle)
Each class does one job only.
- `Movie` only holds movie info.
- `Seat` only tracks availability of one seat.
- `BookingService` only handles booking logic.
- `NotificationService` only sends notifications.

If `Booking` also sent notifications, that would be a violation.

### OCP (Open/Closed Principle)
Open for extension, closed for modification.
- To add a new payment method (say, NetBanking), you just create `NetBankingPayment : public Payment`. You do not touch `BookingService` at all.

### LSP (Liskov Substitution Principle)
Subclasses should be replaceable by their parent.
- Anywhere a `Payment*` is used, you can pass `CardPayment*`, `UPIPayment*`, or `WalletPayment*` without breaking the program.

### ISP (Interface Segregation Principle)
Do not force a class to implement methods it does not need.
- `BookingService`, `PaymentService`, and `NotificationService` are separate. If they were one big service class, a class that only needs booking would be forced to know about notifications too.

### DIP (Dependency Inversion Principle)
High-level modules should not depend on low-level modules. Both should depend on abstractions.
- `BookingService` depends on `Payment*` (an abstraction), not on `CardPayment` or `UPIPayment` directly.

---

## Class Diagram (text form)

```
Movie
  |
 Show ---- Screen ---- Seat
  |
Booking ---- Customer
  |
Ticket

Theater
  |
  +--- Screen (1 to many)

Payment (abstract)
  |
  +--- CardPayment
  +--- UPIPayment
  +--- WalletPayment

BookingService
PaymentService
NotificationService
```

---

## Booking Flow (step by step)

```
1. Customer browses movies
2. Customer selects a movie and views available shows
3. Customer selects a show and views available seats
4. Customer picks seats
5. BookingService creates a Booking, marks seats as reserved
6. PaymentService processes payment using chosen payment method
7. If payment succeeds: Booking is confirmed, Ticket is generated
8. If payment fails: Booking is cancelled, seats are released
9. NotificationService sends confirmation to customer
```

---

## Concurrency note (important for interviews)

In a real system, two customers can try to book the same seat at the same time.

**Problem:** Both read the seat as "available", both proceed, both book — now two people have the same seat.

**Solution:**
- Use a mutex lock when checking and marking seat availability.
- Or use database-level transactions with row locks.
- For an SDE-1 interview, saying "I would use a mutex around the seat booking block" is sufficient.

---

## Summary — what this design shows

- OOP: Encapsulation, Inheritance, Polymorphism, Abstraction
- Relationships: Association, Aggregation, Composition
- Strategy Pattern: for pluggable payment methods
- Factory Pattern: for creating payment objects cleanly
- SOLID Principles: SRP, OCP, LSP, ISP, DIP
- Clean service separation: BookingService, PaymentService, NotificationService
- Concurrency awareness: mutex for seat availability

This is the level expected at an SDE-1 Low-Level Design interview.
