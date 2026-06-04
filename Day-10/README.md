# Day 10 - Interface Segregation Principle (ISP)

## What I worked on
- Learned the **Interface Segregation Principle (ISP)** from the SOLID principles.
- Understood why a class should not be forced to depend on methods it does not use.
- Practiced splitting large interfaces into smaller role-based interfaces.
- Solved examples involving workers, printers, and an online learning platform.

## Questions / tasks solved
- Refactored a worker design so humans and robots are not forced into the same interface. (`CodingTask1.cpp`)
- Refactored a multi-function printer design into small printer capability interfaces. (`Codingtask2.cpp`)
- Built an online learning platform example where each role only implements the behavior it actually needs. (`OnlineLearningPlatform.cpp`)

## Important learnings (revision notes)
### 1) What ISP means
- ISP says clients should not be forced to depend on methods they do not need.
- In practice, this means one large interface should often be broken into smaller focused interfaces.
- A class should implement only the behavior that truly belongs to it.

### 2) Why large interfaces cause problems
- A fat interface can force unrelated classes to implement unnecessary methods.
- That leads to awkward empty methods, fake implementations, or unsupported behavior.
- It also makes designs harder to understand and maintain.

### 3) Main design lesson
- Split interfaces by capability, role, or behavior.
- Let each class combine only the interfaces that match its real responsibility.
- This creates cleaner abstractions and usually works very well with composition and multiple inheritance of interfaces.

## File-by-file explanation
### `CodingTask1.cpp`
- The commented code at the top shows the original bad design:
  - `Worker` has `work()`
  - `Worker` also has `eat()`
- That design violates ISP because not every worker type should be forced to support eating.

#### Refactored design
- The code splits the interface into:
  - `Workable`
  - `Eatable`
- Then the classes are:
  - `humanWorkers` inherits from `Workable` and `Eatable`
  - `RobotWorkers` inherits only from `Workable`

#### Why this follows ISP
- Human workers can both work and eat, so they implement both interfaces.
- Robot workers only work, so they are not forced to implement `eat()`.
- This is the core idea of ISP: expose only the methods a class actually needs.

#### Helper functions
- `humanwork(humanWorkers* h1)` calls:
  - `work()`
  - `eat()`
- `robowork(RobotWorkers* r1)` calls:
  - `work()`

- The functions clearly separate human-only and robot-only behavior.

### `Codingtask2.cpp`
- The commented code shows the original bad design:
  - `MultiFunctionPrinter`
  - `print()`
  - `scan()`
  - `fax()`
- This violates ISP because not every printer supports all three features.

#### Refactored design
- The large printer interface is split into three smaller interfaces:
  - `Print`
  - `Scan`
  - `Fax`
- Two concrete classes are created:
  - `BasicPrinter` implements only `Print`
  - `OfficePrinter` implements `Print`, `Scan`, and `Fax`

#### Why this follows ISP
- A basic printer should not be forced to implement scanning or faxing.
- An office printer can support all three features, so it combines all three interfaces.
- This keeps interfaces small and capability-based.

#### Helper functions
- `doPrint(Print* p)` calls `print()`
- `doScan(Scan* s)` calls `scan()`
- `doFax(Fax* f)` calls `fax()`

- These functions show how client code can depend only on the exact capability it needs.

#### `main()` flow
1. A `BasicPrinter` object is created.
2. An `OfficePrinter` object is created.
3. The basic printer is used only for printing.
4. The office printer is used for printing, scanning, and faxing.

- This is a very clean ISP example because each device only exposes valid functionality.

### `OnlineLearningPlatform.cpp`
- This file models an online learning platform using role-based interfaces.
- The interfaces are split by capability:
  - `Videos`
  - `Courses`
  - `Assignment`

#### Concrete roles
- `Student` inherits from `Videos`
- `TeachingAssistant` inherits from `Assignment`
- `Faculty` inherits from `Courses`

#### Why this follows ISP
- A student only watches videos, so it implements `watchVideos()`.
- A teaching assistant grades assignments, so it implements `gradeAssignment()`.
- A faculty member uploads or teaches courses, so it implements `uploadCourses()`.
- No role is forced to implement extra methods that do not belong to it.

#### Helper functions
- `watch(Videos* v)` calls `watchVideos()`
- `work(Assignment* a)` calls `gradeAssignment()`
- `teach(Courses* c)` calls `uploadCourses()`

- These functions show that each client depends only on the relevant interface.

#### `main()` flow
1. A `Student` object is created.
2. A `TeachingAssistant` object is created.
3. A `Faculty` object is created.
4. Each one is used only through the interface that matches its responsibility.

- This example is useful because it shows ISP in a real-world role-based system.

## Quick checklist for ISP
- Ask: **Is this interface forcing unrelated methods on a class?**
- Ask: **Can I split this big interface into smaller behavior-based interfaces?**
- Ask: **Does each class implement only what it actually needs?**
- If the answer is no, the design may be violating ISP.

## Why this matters in LLD
- It keeps interfaces small and easy to understand.
- It avoids dummy or unsupported implementations.
- It improves maintainability because changes stay localized.
- It helps model real-world roles and capabilities more accurately.
- It makes client code cleaner because each client depends only on what it uses.

## Common pitfalls / improvements to remember
- `CodingTask1.cpp` uses concrete parameter types in helper functions (`humanWorkers*` and `RobotWorkers*`). The design could be made even more flexible by accepting `Workable*` or `Eatable*` where appropriate.
- `CodingTask1.cpp` allocates objects with `new` but does not delete them afterward.
- Interface-like base classes across these files do not define virtual destructors, which is a good improvement when using polymorphism.
- Naming can be made more consistent, for example `humanWorkers` and `RobotWorkers` use different capitalization styles.
- `OnlineLearningPlatform.cpp` uses `uploadCourses()` but the printed message says teaching a course; the naming can be tightened for clarity.
