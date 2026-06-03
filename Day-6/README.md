# Day 6 - Relationships in OOP: Association, Aggregation, and Composition

## What I worked on
- Learned the three important object relationships used in Low Level Design:
  - **Association**
  - **Aggregation**
  - **Composition**
- Understood how object lifetime and ownership decide which relationship to use.
- Practiced these concepts through small examples and a **Library Management System** model.

## Questions / tasks solved
- Basic **association** example with `Student` and `Teacher`. (`Association.cpp`)
- Basic **aggregation** example with `Department` and `Employee`. (`Aggregation.cpp`)
- Basic **composition** example with `Car` and `Engine`. (`Composition.cpp`)
- Aggregation practice task with multiple employees inside a department. (`CodingTask1.cpp`)
- Composition practice task with a car internally owning an engine. (`CodingTask2.cpp`)
- Combined relationship example through a **Library Management System**. (`LibraryManagementSyste.cpp`)

## Important learnings (revision notes)
### 1) Association
- Association means one class **uses** another class.
- Both objects can exist **independently**.
- There is **no ownership**.
- Example: a `Student` can study with a `Teacher`, but both can exist separately.

### 2) Aggregation
- Aggregation means one class **has** another class, but does **not own its full lifetime**.
- The contained objects are usually created **outside** and passed in through pointers or references.
- If the container object is destroyed, the contained objects can still exist.
- Example: a `Department` has `Employee` objects, but employees can exist even without that department.

### 3) Composition
- Composition is a **stronger has-a relationship**.
- The contained object is usually created **inside** the parent object.
- The child object's lifetime depends on the parent object's lifetime.
- Example: a `Car` has an `Engine`, and the engine is part of the car itself.

### 4) Quick difference
- **Association** = uses-a relationship
- **Aggregation** = has-a relationship with independent lifetime
- **Composition** = has-a relationship with dependent lifetime

## Library Management System relationship diagram
```text
                +-----------+
                |  Library  |
                +-----------+
                 /         \
                /           \
       Aggregation      Aggregation
              /             \
             /               \
      +------+          +---------+
      | Book |          | Member  |
      +------+          +---------+
           ^                |
           |                |
           | Association    |
           +----------------+

Librarian -------- Association -------- Library
```

## Library Management System code explanation
The file `LibraryManagementSyste.cpp` is a simple design example that shows how different classes in a library can interact using OOP relationships.

### 1) `Book` class
- `Book` stores:
  - `bookId`
  - `title`
- It has a `display()` function to print the book details.
- This class represents an individual book object in the system.

### 2) `Member` class
- `Member` stores:
  - `memberId`
  - `name`
- It has:
  - `display()` to print member details
  - `borrowBook(Book* book)` to interact with a book
- The method `borrowBook()` creates an **association** between `Member` and `Book`.
- A member can borrow a book, but the member does not own or create the book object.

### 3) `Librarian` class
- `Librarian` stores:
  - `librarianId`
  - `name`
- It has `manageLibrary()` which prints a message that the librarian is managing the library.
- This represents an **association** between `Librarian` and `Library`.
- The librarian interacts with the library, but is not stored inside the `Library` class in this code.

### 4) `Library` class
- `Library` stores:
  - `libraryName`
  - `vector<Book*> books`
  - `vector<Member*> members`
- It provides:
  - `addBook(Book* book)`
  - `addMember(Member* member)`
  - `displayBooks()`
  - `displayMembers()`

This class is the central manager of the system.

The `books` vector and `members` vector show **aggregation** because:
- `Book` and `Member` objects are created outside the library in `main()`
- The library only stores their addresses
- Their lifetime is independent of the `Library` object

### 5) `main()` flow
The `main()` function shows the complete working sequence:

1. Two `Book` objects are created: `b1` and `b2`
2. Two `Member` objects are created: `m1` and `m2`
3. One `Librarian` object is created: `l1`
4. One `Library` object is created: `lib`
5. Books are added to the library using `addBook()`
6. Members are added to the library using `addMember()`
7. The library displays all books
8. The library displays all members
9. A member borrows a book using `m1.borrowBook(&b1)`
10. The librarian manages the library using `l1.manageLibrary()`

This gives a full mini-example of how multiple classes collaborate in a real-world model.

## Relationships used in the library code
### `Library` and `Book`
- Relationship: **Aggregation**
- Reason: books are created separately and then added to the library

### `Library` and `Member`
- Relationship: **Aggregation**
- Reason: members are created separately and then registered in the library

### `Member` and `Book`
- Relationship: **Association**
- Reason: a member interacts with a book through `borrowBook()`

### `Librarian` and `Library`
- Relationship: **Association**
- Reason: the librarian works with the library using behavior, but is not owned by it in this code

## Why this matters in LLD
- It teaches how to model real-world systems using the correct object relationship.
- It improves class design by making ownership and dependency clear.
- It helps avoid confusion about which object controls another object's lifetime.
- These relationships are heavily used in systems like school apps, e-commerce, banking, and library software.

## Common pitfalls / improvements to remember
- The file name `LibraryManagementSyste.cpp` looks like it is missing the final `m` in `System`.
- Since pointers are being stored, later you can learn when to use references, smart pointers, or ownership rules more clearly.
- Some display functions can be marked `const` in future improvements.
- Class naming can be kept fully consistent with one style across the project.
