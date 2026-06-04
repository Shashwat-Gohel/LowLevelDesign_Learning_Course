# Day 8 - Open Closed Principle (OCP)

## What I worked on
- Learned the **Open Closed Principle (OCP)** in object-oriented design.
- Understood why code should be **open for extension** but **closed for modification**.
- Compared a **bad OCP example** with a **good abstraction-based design**.
- Practiced OCP through two refactoring tasks and one payment-system style example for a food delivery app.

## Questions / tasks solved
- Example of **bad OCP design** using `if-else` conditions for payment types. (`BadOCP.cpp`)
- Example of **good OCP design** using abstraction and inheritance for payment methods. (`GoodOCP.cpp`)
- Refactoring task for notification sending using separate notification classes. (`codingtask.cpp`)
- Refactoring task for discount calculation using separate discount strategy classes. (`CodingTask2.cpp`)
- Food delivery app payment model showing how multiple payment methods can work through one common interface. (`FoodDeliveryApp.cpp`)

## Important learnings (revision notes)
### 1) Open Closed Principle (OCP)
- OCP says software entities should be:
  - **open for extension**
  - **closed for modification**
- This means when a new feature is added, we should try to extend the system instead of changing old working code.
- Repeatedly editing old logic can introduce bugs and make maintenance harder.

### 2) Why `if-else` chains are often a problem
- A long `if-else` or `switch` based on type is often a sign that OCP is being violated.
- Every new type usually forces us to edit the same method again.
- That makes the class fragile because one new change can affect existing behavior.

### 3) How abstraction solves OCP
- OCP is commonly achieved using:
  - abstract classes
  - interfaces
  - inheritance
  - polymorphism
- Instead of modifying one big function, we create a new class for the new behavior.
- The common parent provides the contract, and child classes provide their own implementation.

## File-by-file explanation
### `BadOCP.cpp`
- The `PaymentService` class has `processPayment(string type)`.
- It checks the payment type using conditions:
  - `UPI`
  - `CARD`
  - `WALLET`
- The file comment explains why this is bad for OCP:
  - every new payment type requires modifying existing code
  - modifying old code may introduce bugs
- The comment also states the solution clearly:
  - use **abstraction**

### `GoodOCP.cpp`
- This file shows the improved design using an abstract base class:
  - `Payment`
- `Payment` contains:
  - `virtual void paymentprocess() = 0;`
- Then different payment types extend it:
  - `UPIPayment`
  - `Cardpayment`
  - `Walletpayment`
- Each derived class provides its own `paymentprocess()` implementation.
- The final comment explains the key OCP idea:
  - if a new payment type like PayPal is needed, we add a new class
  - we do not modify the existing `Payment` abstraction

### `codingtask.cpp`
- The top commented code shows an old `NotificationService` design:
  - `sendNotification(string type)`
  - it uses conditions for `SMS` and `EMAIL`
- The task asks to refactor it to follow OCP.
- The final code introduces:
  - abstract `NotificationService`
  - `SMSNotification`
  - `EmailNotification`

#### `NotificationService`
- Declares:
  - `virtual void send() = 0;`
- This works as the common contract for all notification types.

#### `SMSNotification`
- Implements `send()`
- Prints:
  - `Sending SMS Notification`

#### `EmailNotification`
- Implements `send()`
- Prints:
  - `Sending Email Notification`

#### `main()` flow
1. A `NotificationService*` pointer is declared.
2. It points to `SMSNotification`.
3. `send()` is called.
4. It is then assigned to `EmailNotification`.
5. `send()` is called again.

- This follows OCP because a new notification type can be added as another derived class.

### `CodingTask2.cpp`
- The top comment shows the old `DiscountCalculator` design:
  - `calculateDiscount(string customerType)`
  - it checks `REGULAR` and `PREMIUM` with `if` conditions
- The task asks to refactor it so OCP is not violated.
- The final design introduces:
  - abstract `Discount`
  - `RegularDiscount`
  - `PremiumDiscount`

#### `Discount`
- Declares:
  - `virtual int calculateDiscount() = 0;`
- This becomes the common discount contract.

#### `RegularDiscount`
- Returns:
  - `5`

#### `PremiumDiscount`
- Returns:
  - `10`

#### `main()` flow
1. A `Discount*` is created for `RegularDiscount`.
2. The regular discount is printed as `5%`.
3. Another `Discount*` is created for `PremiumDiscount`.
4. The premium discount is printed as `10%`.

- If a new customer type is needed later, we can add another class instead of changing old calculation logic.

### `FoodDeliveryApp.cpp`
- This file is a more realistic example of OCP using a food delivery style payment system.
- The abstract base class is:
  - `SwigyPayment`
- It declares:
  - `virtual void processpayment() = 0;`
  - `virtual ~SwigyPayment() = default;`
- Different payment methods inherit from it:
  - `UPIPayment`
  - `CardPayment`
  - `WalletPayment`
  - `NetBankingPayment`

#### Why this example is important
- All payment methods follow the same contract.
- The system can store all payment types in:
  - `vector<SwigyPayment*> payments`
- The loop calls `processpayment()` on each object using polymorphism.
- This is one of the biggest practical benefits of OCP:
  - the client code works with the parent type
  - the specific behavior comes from the child class

#### File comment meaning
- The final comment explains that `SwigyPayment` acts as a **contract**.
- Because it is abstract, each payment type must provide its own implementation.
- At the same time, the system can still work through one common interface.

## Quick difference summary
- **Bad OCP** = modifying old class logic for every new case
- **Good OCP** = extending behavior by adding new classes
- **Abstraction** = common contract
- **Polymorphism** = same call, different behavior depending on object type

## Why this matters in LLD
- It makes systems easier to scale when new features are added.
- It reduces risk because working code does not need to be edited again and again.
- It improves readability by moving each behavior into its own class.
- It is very useful in payment systems, notifications, discount engines, delivery systems, and many real-world designs.

## Common pitfalls / improvements to remember
- `GoodOCP.cpp` defines the structure well, but `main()` does not demonstrate calling the payment classes.
- `codingtask.cpp` and `CodingTask2.cpp` allocate objects with `new` but do not delete them afterward.
- `FoodDeliveryApp.cpp` also stores raw pointers in a vector without cleanup, so later this can be improved using smart pointers.
- Naming can be made more consistent across files, for example `paymentprocess()` and `processpayment()` can follow one style.
- The class name `SwigyPayment` likely intends `SwiggyPayment`, but the design idea is still clear.
