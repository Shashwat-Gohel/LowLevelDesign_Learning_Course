# Hotel Management System - SDE 1 Interview Revision Notes

# Problem Statement

Design a Hotel Management System that supports:

* Room Search
* Room Booking
* Check-In
* Check-Out
* Payment Processing
* Reservation Management

---

# Requirements

## Customer Features

* Search available rooms
* Book a room
* Cancel reservation
* Check-In
* Check-Out
* Make Payment

---

## Hotel Features

* Manage rooms
* Track room availability
* Manage reservations
* Generate invoices
* Process payments

---

# Entity Identification

## Actors

```text
Guest

Hotel Staff
```

---

## Business Objects

```text
Hotel

Room

Guest

Reservation

Payment

Invoice
```

---

## Records

```text
ReservationHistory

PaymentHistory

InvoiceDetails
```

---

## Containers

```text
Hotel

Room
```

---

## Services

```text
ReservationService

PaymentService

NotificationService
```

---

# Responsibilities

## Hotel

```text
Manage rooms and reservations.
```

---

## Room

```text
Represent a hotel room and track availability.
```

---

## Guest

```text
Book rooms and manage reservations.
```

---

## Reservation

```text
Manage booking information.
```

---

## Payment

```text
Process reservation payments.
```

---

## Invoice

```text
Store billing information.
```

---

# Relationships

## Association

```text
Guest ↔ Reservation

Reservation ↔ Payment

Invoice ↔ Reservation
```

---

## Aggregation

```text
Hotel
    └── Reservations
```

---

## Composition

```text
Hotel
    └── Rooms
```

Reason:

Rooms are part of a hotel.

---

## Inheritance

```text
Room
│
├── StandardRoom
├── DeluxeRoom
└── SuiteRoom
```

---

# Class Design

---

# Hotel

## Attributes

```cpp
hotelId

hotelName

location

vector<Room*> rooms
```

## Methods

```cpp
addRoom()

getRooms()

searchAvailableRooms()
```

---

# Room

## Attributes

```cpp
roomId

roomNumber

roomType

pricePerNight

isAvailable
```

## Methods

```cpp
bookRoom()

releaseRoom()

isAvailable()
```

---

# Guest

## Attributes

```cpp
guestId

name

email

phoneNumber
```

## Methods

```cpp
searchRoom()

bookRoom()

cancelReservation()
```

---

# Reservation

## Attributes

```cpp
reservationId

Guest* guest

Room* room

checkInDate

checkOutDate

reservationStatus
```

## Methods

```cpp
confirmReservation()

cancelReservation()

getReservationDetails()
```

---

# Payment

## Attributes

```cpp
paymentId

amount

paymentStatus

paymentTime
```

## Methods

```cpp
processPayment()
```

---

# Invoice

## Attributes

```cpp
invoiceId

reservationId

totalAmount

invoiceDate
```

## Methods

```cpp
generateInvoice()
```

---

# Design Patterns

## Strategy Pattern

### Problem

Different room pricing policies.

Examples:

```text
Normal Pricing

Weekend Pricing

Holiday Pricing

Seasonal Pricing
```

---

### Interface

```cpp
PricingStrategy
```

### Methods

```cpp
calculatePrice()
```

---

### Concrete Strategies

```cpp
NormalPricingStrategy

WeekendPricingStrategy

HolidayPricingStrategy
```

---

# Factory Pattern

### Problem

Create different room types.

```text
Standard Room

Deluxe Room

Suite Room
```

### Factory

```cpp
RoomFactory
```

---

# SOLID Principles

## SRP

```text
Room
→ Room Information

Reservation
→ Booking Information

Payment
→ Payment Processing

Invoice
→ Billing Information
```

---

## OCP

New pricing policies can be added without modifying existing code.

---

## LSP

```text
Room

StandardRoom

DeluxeRoom

SuiteRoom
```

can be used interchangeably.

---

## ISP

Separate services:

```text
ReservationService

PaymentService

NotificationService
```

---

## DIP

Services depend on abstractions like:

```cpp
PricingStrategy
```

instead of concrete implementations.

---

# High Level Flow

```text
Guest
    ↓
Search Room
    ↓
Select Room
    ↓
Create Reservation
    ↓
Make Payment
    ↓
Generate Invoice
    ↓
Check-In
    ↓
Check-Out
```

---

# One-Minute Interview Summary

```text
Actors:
Guest, Hotel Staff

Entities:
Hotel, Room, Guest, Reservation, Payment, Invoice

Composition:
Hotel → Rooms

Aggregation:
Hotel → Reservations

Inheritance:
Room → Standard, Deluxe, Suite

Patterns:
Strategy Pattern for Pricing
Factory Pattern for Room Creation

Flow:
Search Room → Reservation → Payment → Invoice → Check-In → Check-Out
```

This is more than sufficient for a typical SDE-1 Hotel Management System LLD interview.
