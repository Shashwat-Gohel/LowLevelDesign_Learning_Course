# Day 7 - SRP and Cohesion in Object-Oriented Design

## What I worked on
- Learned the **Single Responsibility Principle (SRP)** and why one class should have only one reason to change.
- Understood the idea of **cohesion** and how strongly related methods inside a class should be.
- Compared a **bad SRP example** with a **good SRP refactor**.
- Practiced SRP through two refactoring tasks: one based on `Employee` and one based on `Order`.

## Questions / tasks solved
- Example of **bad SRP design** where one class handles multiple unrelated responsibilities. (`BadSRP.cpp`)
- Example of **good SRP design** where responsibilities are separated into different classes. (`GoodSRP.cpp`)
- Short concept example showing **high cohesion** and **low cohesion**. (`Cohesion.cpp`)
- Refactoring task that separates employee data, salary calculation, database saving, email sending, and printing. (`codingtask.cpp`)
- Refactoring task that separates order data, payment handling, invoice generation, and email notification. (`CodingTask2.cpp`)

## Important learnings (revision notes)
### 1) Single Responsibility Principle (SRP)
- SRP says a class should have only **one responsibility**.
- That also means a class should have only **one reason to change**.
- If one class handles registration, database logic, emails, and reports together, it becomes harder to maintain.
- Splitting responsibilities makes code easier to test, update, and reuse.

### 2) Cohesion
- Cohesion tells us how strongly the methods of a class are related to one another.
- **High cohesion** means most methods belong to the same purpose.
- **Low cohesion** means the class mixes different kinds of work that do not naturally belong together.
- Good design usually tries to keep **high cohesion** and **low coupling**.

### 3) SRP and cohesion connection
- When SRP is followed well, cohesion usually becomes better.
- A focused class naturally groups related behavior together.
- A class that breaks SRP often also shows low cohesion.

## File-by-file explanation
### `BadSRP.cpp`
- The `User` class contains:
  - `registerUser()`
  - `sendEmail()`
  - `savetoDB()`
  - `generatePDF()`
- These responsibilities belong to different concerns:
  - user registration
  - communication
  - persistence
  - reporting
- The final comment in the file clearly states that this is a **bad SRP design** because one class has four reasons to change.
- One extra thing to notice is that `main()` declares `User* user;` without creating an object before calling methods on it. That is unsafe in C++, but the file is still useful as a design example.

### `GoodSRP.cpp`
- This file improves the previous design by separating responsibilities into four classes:
  - `User`
  - `Email`
  - `Database`
  - `Report`
- Each class has only one main job:
  - `User` handles registration
  - `Email` handles sending email
  - `Database` handles saving data
  - `Report` handles report generation
- This is a clean demonstration of SRP because each class is focused and easier to change independently.

### `Cohesion.cpp`
- The comment above `Payment` says it has **very high cohesion** because all methods are related to payment work:
  - `processPayment()`
  - `refundPayment()`
  - `confirmPayment()`
- The comment above `Employee` says it has **low cohesion** because its methods are unrelated:
  - `saveUser()`
  - `processPayment()`
  - `sendEmail()`
- This file is a short theory example, but it explains the concept clearly.

### `codingtask.cpp`
- The top commented code shows an `Employee` class that originally had:
  - `calculateSalary()`
  - `saveToDB()`
  - `sendEmail()`
- The task asks to refactor it so SRP is not violated.
- The final solution separates the design into:
  - `Employee` as the entity class
  - `SalaryService` for salary calculation
  - `EmployeeRepository` for database saving
  - `NotificationService` for email sending
  - `EmployeePrinter` for output/presentation

#### `Employee` class
- Stores:
  - `name`
  - `surname`
  - `baseSalary`
  - `bonus`
- It only keeps employee data and getter methods.
- This makes it a clean **entity/data holder**.

#### `SalaryService`
- `calculateSalary(Employee &emp)` returns:
  - base salary + bonus
- This class has only one job: salary calculation.

#### `EmployeeRepository`
- `save(Employee &emp)` prints a message about saving the employee to the database.
- This class represents the persistence responsibility.

#### `NotificationService`
- `sendEmail(Employee &emp)` prints an email notification message.
- This class handles only communication responsibility.

#### `EmployeePrinter`
- `print(Employee &emp)` displays employee details.
- This separates presentation logic from business and storage logic.

#### `main()` flow
1. An `Employee` object is created.
2. `EmployeePrinter` shows the employee details.
3. `SalaryService` calculates the total salary.
4. `EmployeeRepository` saves the employee.
5. `NotificationService` sends the email.

- This is a good SRP-based refactor because each class now has one clear purpose.

### `CodingTask2.cpp`
- The top comment shows the original `Order` class idea with three mixed responsibilities:
  - `processPayment()`
  - `generateInvoice()`
  - `sendEmail()`
- The file refactors this into separate classes.

#### `Order` class
- Stores:
  - `username`
  - `name`
  - `price`
  - `discount`
  - `manufacturer`
- It also provides getter methods and `getFinalprice()`.
- This class works as the data holder for order information.

#### `Payment`
- `processPayment(Order& ord)` calculates the final amount using:
  - price - discount
- This keeps payment logic separate from the order entity.

#### `generateInvoice`
- `generateReceipt(Order& ord)` prints:
  - product name
  - original price
  - discount
  - final price
- This class handles invoice/receipt generation responsibility.

#### `NotificationService`
- `EmailService(Order& ord)` prints an email notification for the user.
- This keeps notification logic separate from payment and invoice logic.

#### `main()` flow
1. An `Order` object is created.
2. `Payment` processes the order amount.
3. `generateInvoice` prints the receipt.
4. `NotificationService` sends the email message.

- This example again shows how SRP improves clarity by splitting one large class into smaller focused classes.

## Quick difference summary
- **Bad SRP** = one class performs many unrelated tasks
- **Good SRP** = each class handles one clear responsibility
- **High cohesion** = methods inside a class belong to the same purpose
- **Low cohesion** = methods inside a class are mixed and unrelated

## Why this matters in LLD
- It makes systems easier to maintain when requirements change.
- It reduces the chance that one small change breaks unrelated features.
- It improves readability because class responsibilities become obvious.
- It helps in real projects where database, business logic, notifications, and presentation should usually stay separate.

## Common pitfalls / improvements to remember
- In `BadSRP.cpp`, `User* user;` is used without object creation, so it should not be treated as safe executable code.
- In `CodingTask2.cpp`, the class name `generateInvoice` starts with a lowercase letter, while other class names use uppercase style. Keeping naming consistent would improve readability.
- `CodingTask2.cpp` stores `manufacturer` in `Order`, but it is not used in the printed output.
- Some getter methods across the files can be marked `const` in future improvements.
- A few method names can be standardized more cleanly, such as `savetoDB()` vs `saveToDB()` and `getFinalprice()` vs `getFinalPrice()`.
