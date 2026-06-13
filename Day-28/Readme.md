# Day 28 - E-Commerce System (Amazon / Flipkart) - LLD Interview

---

## Problem Statement

Design an E-Commerce platform where a customer can search for products, add them to a cart, place an order, and make payment.

---

## What this system needs to do (Requirements)

### Customer can:
- Browse and search products
- Add products to cart
- Remove products from cart
- Place an order (checkout)
- Make payment (card, UPI, wallet)
- Cancel an order

### System must:
- Track product stock (inventory)
- Reduce stock when an order is placed
- Restore stock if an order is cancelled
- Process payment using different methods
- Generate an order with a status (placed, shipped, delivered, cancelled)

---

## How to identify entities (the classes you need)

| Entity | What it represents |
|---|---|
| Customer | The person shopping on the platform |
| Product | An item available for sale with price and stock |
| Cart | A temporary list of items a customer wants to buy |
| Order | A confirmed purchase record |
| Inventory | Tracks stock count for all products (Singleton) |
| Payment | The payment record for an order |
| OrderService | Orchestrates the checkout and order creation flow |

---

## Relationships between classes

### Association (they know each other, but neither owns the other)
- Customer and Order: A customer places an order. An order belongs to one customer.
- Order and Payment: A payment is made for an order.

### Aggregation (parent can exist without child)
- Cart has Products: Products exist independently. Removing from cart does not delete the product.
- Order has Products: Products can exist after the order is placed.

### Composition (child cannot exist without parent)
- CartItem is tightly tied to Cart. A CartItem (product + quantity pairing) has no meaning outside a cart.

### Inheritance (is-a relationship)
- Product is the base class.
- Electronics, Clothing, Grocery all extend Product.
- This allows category-specific logic (e.g., Electronics has a warranty field).

- Payment is the base class (Strategy Pattern).
- CardPayment, UPIPayment, WalletPayment all extend Payment.

---

## Design Patterns used and why

### Strategy Pattern (for Payment)

**Problem:** Order checkout needs to support multiple payment methods. Writing `if (type == "CARD")` inside OrderService breaks OCP.

**Solution:** `Payment` is an abstract class with a pure virtual `processPayment()`. Each payment type is a separate class.

```
Payment (abstract)
    |--- CardPayment
    |--- UPIPayment
    |--- WalletPayment
```

### Singleton Pattern (for Inventory)

**Problem:** There is only one inventory for the whole platform. If multiple objects manage stock separately, they will go out of sync. Two orders might both read "1 unit left" and both succeed, making stock go to -1.

**Solution:** Make `Inventory` a Singleton. There is exactly one instance of it for the whole application. All stock reads and writes go through this one object.

```cpp
// Usage
Inventory& inv = Inventory::getInstance();
inv.updateStock("P001", -1);  // reduce by 1 when order placed
inv.updateStock("P001", +1);  // restore by 1 when order cancelled
```

### Factory Pattern (for Product creation)

**Problem:** You do not want OrderService to do `new Electronics(...)` directly. That is a hard dependency.

**Solution:** `ProductFactory::createProduct("ELECTRONICS", ...)` returns the right subclass.

---

## SOLID Principles — what they mean and where they apply here

### SRP (Single Responsibility Principle)
- `Product` only holds product info.
- `Cart` only manages the list of items to buy.
- `Order` only tracks the purchase record and status.
- `Inventory` only tracks stock.
- `OrderService` only handles the checkout flow.
- `Payment` (and its subclasses) only handle payment.

### OCP (Open/Closed Principle)
- To add NetBanking: create `NetBankingPayment : public Payment`. You do not touch OrderService.
- To add a new product category: create `Sports : public Product`. You do not touch existing products.

### LSP (Liskov Substitution Principle)
- Anywhere `Payment*` is used, `CardPayment*`, `UPIPayment*`, or `WalletPayment*` can be passed.
- Anywhere `Product*` is used, `Electronics*` or `Clothing*` can be passed.

### ISP (Interface Segregation Principle)
- Inventory, Cart, OrderService are separate. A class that only needs to update stock is not forced to know about cart logic.

### DIP (Dependency Inversion Principle)
- `OrderService` depends on `Payment*` (abstraction), not `CardPayment` directly.
- `OrderService` depends on `Inventory` via its interface, not a concrete DB call.

---

## The Singleton pattern — how to write it in C++

This is the most commonly asked pattern for Inventory. Know it by heart.

```cpp
class Inventory {
private:
    static Inventory* instance;    // the one and only object
    unordered_map<string, int> stock;

    Inventory() {}                 // private constructor: no one can do new Inventory()

public:
    // Disable copy and assignment so no second copy can be made
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    static Inventory& getInstance() {
        static Inventory instance;   // created only once (thread-safe in C++11)
        return instance;
    }

    void setStock(const string& productId, int qty) { stock[productId] = qty; }
    int  getStock(const string& productId)           { return stock[productId]; }
    void updateStock(const string& productId, int delta) { stock[productId] += delta; }
};
```

---

## Class Diagram (text form)

```
Customer -----> Cart -----> CartItem -----> Product
Customer -----> Order (association)

Order -----> Product (list)
Order -----> Payment (association)

Product (abstract)
    |--- Electronics
    |--- Clothing
    |--- Grocery

Payment (abstract)
    |--- CardPayment
    |--- UPIPayment
    |--- WalletPayment

Inventory (Singleton)

OrderService  (orchestrates checkout flow)
```

---

## Order Status Flow

```
PLACED
    |
    v
PAYMENT_CONFIRMED
    |
    v
SHIPPED
    |
    v
DELIVERED

OR

CANCELLED   (before shipping, stock is restored)
```

---

## Checkout Flow (step by step)

```
1. Customer browses and searches products
2. Customer adds items to Cart (CartItem = product + quantity)
3. Customer checks out (calls OrderService.placeOrder())
4. OrderService checks stock in Inventory for each item
5. If stock is available: reduce stock, create Order with status PLACED
6. OrderService calls PaymentService with chosen Payment method
7. If payment succeeds: Order status → PAYMENT_CONFIRMED
8. If payment fails: restore stock, cancel Order
9. Order can be tracked by customer
```

---

## Concurrency note (important for interviews)

**Problem:** Two customers buy the last unit of a product at the same time. Both check stock (1 unit), both succeed. Stock becomes -1.

**Solution:**
- Use a mutex inside `Inventory.updateStock()` to make it thread-safe.
- Or use database-level transactions with row-level locks on the product record.
- For SDE-1: saying "I would put a mutex around the stock check and update block" is sufficient.

---

## Summary — what this design shows

- OOP: Encapsulation, Inheritance, Polymorphism, Abstraction
- Relationships: Association, Aggregation, Composition, Inheritance
- Strategy Pattern: for pluggable payment methods
- Singleton Pattern: for Inventory (one shared stock tracker)
- Factory Pattern: for creating product objects by category
- SOLID: SRP, OCP, LSP, ISP, DIP
- Order status state machine
- Concurrency awareness

This is the level expected at an SDE-1 Low-Level Design interview.
