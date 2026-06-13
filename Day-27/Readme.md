# Day 27 - Splitwise (Expense Sharing System) - LLD Interview

---

## Problem Statement

Design an expense sharing system like Splitwise where users can form groups, add shared expenses, and the system tracks who owes whom how much.

---

## What this system needs to do (Requirements)

### User can:
- Create a group and add members
- Add an expense (with a split type)
- View how much they owe or are owed
- Settle a balance with another user

### System must:
- Support three split types: Equal, Exact (fixed amounts), Percentage
- Track balances between every pair of users in a group
- Update balances automatically when a new expense is added

---

## How to identify entities (the classes you need)

| Entity | What it represents |
|---|---|
| User | A person in the system with a name and email |
| Group | A collection of users sharing expenses |
| Expense | One shared cost with an amount and a payer |
| Split | How one user's share of an expense is calculated |
| BalanceSheet | Tracks net balance between pairs of users |
| ExpenseService | Orchestrates expense creation and balance updates |

---

## The most important concept: the Split types

This is what makes Splitwise interesting. When an expense is added, you need to decide how the cost is divided.

### Equal Split
Everyone in the group pays the same amount.

Example: Bill is Rs.300, 3 people. Each owes Rs.100.

### Exact Split
Each person pays a specific fixed amount that you define.

Example: Bill is Rs.300. Alice pays Rs.150, Bob pays Rs.100, Charlie pays Rs.50. The amounts must add up to the total.

### Percentage Split
Each person's share is a percentage of the total.

Example: Bill is Rs.300. Alice: 50%, Bob: 30%, Charlie: 20%. Percentages must add up to 100.

---

## Relationships between classes

### Association (they know each other, but neither owns the other)
- User and Expense: A user pays for an expense. An expense involves multiple users.
- User and Split: Each Split object knows which user it belongs to.

### Aggregation (parent can exist without child)
- Group has Users: Users can exist without the group.
- Group has Expenses: Expenses can exist independently.

### Inheritance (is-a relationship, for the Strategy Pattern)
- Split is the abstract base class.
- EqualSplit, ExactSplit, PercentageSplit all extend Split.
- The Expense holds a list of Split objects.

---

## Design Pattern used and why

### Strategy Pattern (for Split Calculation)

**Problem:** When adding an expense, the way shares are divided changes based on type. If you write `if (type == "EQUAL") ... else if (type == "EXACT")` inside the Expense class, adding a new split type means editing Expense. That breaks OCP.

**Solution:** Create a `Split` abstract class with a `getSplitAmount()` method. Each split type is a separate class that implements its own calculation.

```
Split (abstract base)
    |
    |--- EqualSplit       (amount = total / n)
    |--- ExactSplit       (amount = user-specified value)
    |--- PercentageSplit  (amount = total * percentage / 100)
```

**How it works:** An Expense holds a `vector<Split*>`. Each Split object knows the user it applies to and the amount they owe. ExpenseService calls `calculateSplits()` which populates these amounts, then updates the BalanceSheet.

---

## SOLID Principles — what they mean and where they apply here

### SRP (Single Responsibility Principle)
- `User` only stores user info.
- `Group` only manages its members and its list of expenses.
- `Expense` only stores expense details and its list of splits.
- `ExpenseService` only handles the logic of adding expenses and updating balances.
- `BalanceSheet` only tracks balances between users.

### OCP (Open/Closed Principle)
- To add a new split type (say, ShareBased): create `ShareBasedSplit : public Split`. You do not touch Expense or ExpenseService.

### LSP (Liskov Substitution Principle)
- Anywhere a `Split*` is used, you can pass `EqualSplit*`, `ExactSplit*`, or `PercentageSplit*` without breaking anything.

### ISP (Interface Segregation Principle)
- `Split` only has `getSplitAmount()`. It does not mix in balance tracking or payment methods.

### DIP (Dependency Inversion Principle)
- `ExpenseService` works with `Split*` (abstraction), not the concrete split types directly.

---

## How the BalanceSheet works

The BalanceSheet stores a map: `user A owes user B = amount`.

When an expense is added where Alice paid Rs.300 and it is split equally among Alice, Bob, Charlie:

```
Each person's share = 300 / 3 = 100

Bob owes Alice 100
Charlie owes Alice 100
Alice does not owe anyone (she paid)
```

The BalanceSheet is updated: `balance[Bob][Alice] += 100` and `balance[Charlie][Alice] += 100`.

When Bob settles Rs.100 with Alice: `balance[Bob][Alice] -= 100`, which becomes 0.

---

## Class Diagram (text form)

```
User

Group -----> User (members, aggregation)
Group -----> Expense (list of expenses, aggregation)

Expense -----> User (paidBy, association)
Expense -----> Split (list of splits, composition)

Split (abstract)
    |--- EqualSplit
    |--- ExactSplit
    |--- PercentageSplit

BalanceSheet -----> map<User*, map<User*, double>>

ExpenseService  (orchestrates expense creation + balance update)
```

---

## Expense Flow (step by step)

```
1. User creates a group and adds members
2. User adds an expense: amount, who paid, which users are involved, split type
3. ExpenseService calls calculateSplits() based on the split type
4. For each non-payer, calculate how much they owe the payer
5. Update the BalanceSheet: ower's balance towards payer increases
6. User can view their net balance at any time
7. User settles: balance is reduced, confirmation shown
```

---

## Concurrency note (important for interviews)

**Problem:** Two users in the same group add expenses simultaneously. Both read the BalanceSheet, both update it — one update might overwrite the other.

**Solution:**
- Use a mutex when reading and writing to the BalanceSheet.
- For SDE-1: saying "I would use a mutex or a lock around BalanceSheet updates" is sufficient.

---

## Summary — what this design shows

- OOP: Encapsulation, Inheritance, Polymorphism, Abstraction
- Relationships: Association, Aggregation, Inheritance (Composition inside Expense)
- Strategy Pattern: for pluggable split calculation (Equal, Exact, Percentage)
- SOLID: SRP, OCP, LSP, ISP, DIP
- Balance tracking logic (the key algorithmic piece)
- Concurrency awareness

This is the level expected at an SDE-1 Low-Level Design interview.
