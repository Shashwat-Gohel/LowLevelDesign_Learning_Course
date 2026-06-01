# Day 2 - Getters/Setters, Validation, Safer State Updates

## What I worked on
- Implemented **encapsulation** properly using `private` members.
- Wrote **setters** and **getters** with validation logic.
- Strengthened “state safety” with checks like “don’t allow negative / invalid values”.

## Questions / tasks solved
- `Student` with private `age` and validation in `setAge()`. (`completecode.cpp`)
- `Student` with private `marks` and validation (0–100). (`code1.cpp`)
- `Product` with public `name`, private `price`, validated with `setPrice()`. (`codingTask2.cpp`)
- `BankAccount` with deposit/withdraw and “insufficient funds” guard. (`CodingTask.cpp`)

## Important learnings (revision notes)
### 1) Why getters/setters matter
- They prevent callers from putting the object into an invalid state.
- They let the class enforce rules (range checks, non-negativity, etc.).

### 2) Validation patterns
- Guard invalid values early:
  - Age: `a > 0`
  - Marks: `m > 0 && m <= 100`
  - Price: `p > 0`
- Decide what to do on invalid input:
  - Ignore update, clamp, return error, or log message (I used simple guards).

### 3) Invariants to protect (good interview framing)
- “Balance cannot go negative unless overdraft exists.”
- “Marks must be within allowed grading range.”
- “Price must be positive.”

## Mini-checklist (useful while designing classes)
- What fields must never be directly writable?
- What values can become invalid?
- What should the API do when invalid input comes in?
