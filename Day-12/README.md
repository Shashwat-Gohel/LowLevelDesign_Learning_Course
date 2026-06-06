# Day 12 - Singleton Design Pattern

## What I worked on
- Learned the **Singleton Design Pattern**.
- Understood how to make sure only **one object** of a class is created.
- Practiced different Singleton examples using logger, configuration manager, database manager, game settings, and music player settings.
- Saw both a simple Singleton version and a safer local static version.

## What Singleton means in simple words
- Singleton is a design pattern that allows a class to have **only one object**.
- That single object is shared everywhere in the program.
- Instead of creating many objects, we keep one common object and use it again and again.

## Real-life idea
- Think about the settings of a game.
- The whole game should use the same settings.
- We do not want one screen using volume `80` and another screen using a totally different separate settings object.
- We want one common settings object for the entire application.

That is where Singleton is useful.

## Why do we need Singleton
- Some classes should have only one shared instance.
- If multiple separate objects are created, data can become inconsistent.

### Common use cases
- Logger
- Configuration manager
- Database connection manager
- Application settings
- Cache manager
- Printer spooler

## Main idea of Singleton
A Singleton class usually has:

### 1) Private constructor
- So no one can create objects directly from outside the class.

### 2) Static instance variable
- This stores the single object of the class.

### 3) Public static method
- Usually named `getInstance()`
- This gives access to the one and only object.

## Basic structure
```cpp
class Singleton {
private:
    static Singleton* instance;

    Singleton() {
    }

public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
};
```

## How this works
- `instance` is shared by the class, not by objects.
- At first, it is `nullptr`.
- When `getInstance()` is called for the first time, one object is created.
- Next time `getInstance()` is called, the same object is returned.

## How to identify Singleton in code
If you see:
- private constructor
- static object pointer or static local object
- `getInstance()` method

then it is most likely a Singleton.

## File-by-file explanation

### `completeSingleton.cpp`
- This is the basic Logger Singleton example.
- Class name: `Logger`
- It has:
  - `static Logger* instance`
  - private constructor
  - `static Logger* getInstance()`

### What happens in this file
1. `Logger::getInstance()` is called.
2. If no object exists, one `Logger` object is created.
3. The same pointer is returned every time.
4. Both printed addresses are the same.

### Main learning
- Same class
- Same object
- Same memory address

That proves Singleton is working.

### `ApplicationLogger.cpp`
- This file gives another logger example.
- Two logger pointers are created:
  - `l1`
  - `l2`
- Both call `Logger::getInstance()`
- Both use `log()`

### Important result
- `cout << (l1 == l2)` prints `1`
- This means both pointers are pointing to the same object.

### Extra thing in this file
- This file also contains a second example called thread safer version.
- That version uses:
```cpp
static Loger instance;
```

inside `getInstance()`.

### Why this version is better
- The object is created as a local static object.
- In modern C++, initialization of local static objects is thread-safe.
- It also avoids manual `new` in this example.

## `CodingTask1.cpp`
- This file creates a `ConfigurationManager` Singleton.
- The idea is that application configuration should be controlled from one central object.

### What happens here
- `ConfigurationManager* m1 = ConfigurationManager::getinstance();`
- `ConfigurationManager* m2 = ConfigurationManager::getinstance();`
- Both pointers refer to the same manager object.
- `printConfig()` is used to show configuration messages.

### Main learning
- Configuration is usually something that should stay centralized.
- Singleton is a common pattern for that.

## `DatabaseManagerSingleton.cpp`
- This file creates `DatabaseConnectionManager`.
- In many systems, database connection control is a shared resource.

### What happens here
- First call creates the manager.
- Second call returns the same manager.
- Both `d1` and `d2` use the same object.
- Equality check shows they are the same instance.

### Why this example is useful
- It shows that a manager class often needs controlled shared access.

## `GameSettingSingleton.cpp`
- This file is a very practical Singleton example.
- Game settings should usually be same across the whole game.

### Stored values
- `volume`
- `brightness`
- `Difficulty`

### What happens here
1. `GameSetting::getinstance()` creates the one settings object.
2. Volume is changed using `setVolume(80)`.
3. Settings are displayed using `ShowSetings()`.
4. Another pointer gets the same settings object again.

### Main learning
- If one part of the app changes settings, another part sees the same shared state.
- That is one of the biggest reasons Singleton is used.

## `MusicPlayerSingleton.cpp`
- This file creates `MusicPlayerSettings`.
- This is another settings-based Singleton example.

### Stored values
- `volume`
- `theme`
- `playspeed`

### What happens here
- `m1` gets the Singleton object.
- Some settings functions are called.
- `m2` gets the Singleton object again.
- Address comparison shows both are same.

### Main learning
- A music player also usually needs one shared settings object.

## How to write Singleton step by step

### Step 1: Make constructor private
```cpp
private:
    Singleton() {}
```

- This stops outside code from doing:
```cpp
Singleton s;
```

## Step 2: Create static instance variable
```cpp
static Singleton* instance;
```

- This stores the one shared object.

## Step 3: Create public static getter
```cpp
static Singleton* getInstance() {
    if (instance == nullptr) {
        instance = new Singleton();
    }
    return instance;
}
```

- This creates the object only once.

## Step 4: Define static variable outside the class
```cpp
Singleton* Singleton::instance = nullptr;
```

- Without this, the static member is only declared, not defined.

## How to write `main()` for Singleton
This is the part students usually ask about most.

### Basic pattern
```cpp
int main() {
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();

    cout << s1 << endl;
    cout << s2 << endl;
    cout << (s1 == s2) << endl;
    return 0;
}
```

## What is happening in `main()`
- `s1` gets the Singleton object.
- `s2` also asks for the Singleton object.
- Since only one object exists, both get the same address.
- `s1 == s2` becomes true.

## Easiest way to remember `main()`
- Do not create object using constructor.
- Always call `getInstance()`.
- Store the returned pointer or reference.
- Use that object.

## Wrong way
```cpp
Singleton s1;
Singleton s2;
```

- This is wrong for Singleton.
- It creates multiple objects.
- That defeats the purpose.
- In good Singleton code, constructor is private so this is not even allowed.

## Simple Logger example
```cpp
class Logger {
private:
    static Logger* instance;
    Logger() {}

public:
    static Logger* getInstance() {
        if (instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    }

    void log(string msg) {
        cout << "[LOG] " << msg << endl;
    }
};
```

### Example `main()`
```cpp
int main() {
    Logger* logger1 = Logger::getInstance();
    Logger* logger2 = Logger::getInstance();

    logger1->log("App started");
    logger2->log("User logged in");

    cout << (logger1 == logger2) << endl;
    return 0;
}
```

## Why `static` is important
- `static` belongs to the class, not to each object.
- If `instance` were not static, every object would have its own copy.
- That would break Singleton.

## Why constructor is private
- If constructor is public, anyone can do:
```cpp
Logger l1;
Logger l2;
```

- Then two separate objects would exist.
- So the private constructor protects the "one object only" rule.

## Thread-safe version
Your `ApplicationLogger.cpp` also shows a better modern style:

```cpp
static Loger& getInstance() {
    static Loger instance;
    return instance;
}
```

## Why this version is good
- Very clean
- No manual `new`
- No separate static pointer definition needed
- Thread-safe in modern C++

## `main()` for thread-safe version
```cpp
int main() {
    Loger& loger1 = Loger::getInstance();
    Loger& loger2 = Loger::getInstance();

    loger1.log("Application Started");
    loger2.log("User Logged In");

    cout << (&loger1 == &loger2) << endl;
    return 0;
}
```

## Pointer version vs reference version

### Pointer version
```cpp
Logger* l1 = Logger::getInstance();
```

- Access functions using `->`

### Reference version
```cpp
Loger& l1 = Loger::getInstance();
```

- Access functions using `.`

Both are used, but the local static reference version is often cleaner.

## Advantages of Singleton
- Ensures only one object exists.
- Gives global access to that object.
- Useful for shared resources.
- Saves memory when only one object is needed.
- Keeps common settings centralized.

## Disadvantages of Singleton
- Acts a bit like a global variable.
- Can make testing harder.
- Can increase hidden dependencies in large systems.
- Not always thread-safe if written carelessly.
- Overusing it can make design weak.

## When to use Singleton
Use Singleton when:
- exactly one shared object is needed
- all parts of the program should use the same instance
- centralized control is required

## When not to use Singleton
Avoid Singleton when:
- multiple objects may be needed later
- the class should stay easy to test
- the object is not truly global/shared
- you are using Singleton only for convenience

## Common mistakes in Singleton

### Mistake 1: Public constructor
- If constructor is public, anyone can create many objects.

### Mistake 2: Forgetting static instance variable
- Then the class cannot store one shared object properly.

### Mistake 3: Forgetting to define static variable outside class
- This causes compilation problems.

### Mistake 4: Thinking Singleton means "only one pointer"
- Singleton means only one **object**, not just one variable name.

### Mistake 5: Ignoring thread safety
- Simple lazy Singleton with `new` may not be safe in multi-threaded programs.

## Quick revision checklist
- Is constructor private?
- Is there a static instance?
- Is there a static `getInstance()`?
- Does `getInstance()` always return the same object?
- Is the class really something that should exist only once?

## Very short memory version
- One class
- One object
- Private constructor
- Static instance
- Static getter

## Single Cheat Sheet For Singleton
1. Private Constructor
2. Static Instance
3. Static getInstance()
4. Create Once
5. Return Same Object

## Summary
- `completeSingleton.cpp` shows the basic Logger Singleton.
- `ApplicationLogger.cpp` shows both normal and safer local-static Singleton style.
- `CodingTask1.cpp` uses Singleton for configuration manager.
- `DatabaseManagerSingleton.cpp` uses Singleton for database connection manager.
- `GameSettingSingleton.cpp` uses Singleton for shared game settings.
- `MusicPlayerSingleton.cpp` uses Singleton for shared music player settings.

If you remember one line, remember this:

**Singleton means one class creates and shares only one object for the whole program.**
