# Day 16 - Builder Design Pattern

## What I worked on
- Learned the **Builder Design Pattern**.
- Understood how to construct complex objects step-by-step.
- Practiced implementing a fluent interface using method chaining (returning references to the builder `*this`).
- Practiced examples building custom pizzas and detailed user profiles with optional properties.

---

## What Builder Pattern means in simple words
- **Builder Pattern** is used when an object requires a lot of parameters during creation, especially when many of those parameters are **optional**.
- Instead of creating a massive constructor with 10 arguments (where we have to pass `null` or `false` or empty values for things we don't want), we use a helper class (the Builder).
- The Builder lets us set only the properties we care about, one-by-one, and then finally call `.build()` to get the finished object.

---

## In very simple words
- **Without Builder (Telescoping Constructor - Bad):**
  ```cpp
  // We have to pass false/empty strings for things we don't want
  Pizza p1("Large", true, false, true, false, false, "Thick Crust");
  ```
  - This is very hard to read. What does the third `false` mean? What does the second `true` mean?

- **With Builder (Method Chaining - Good):**
  ```cpp
  Pizza p1 = PizzaBuilder()
              .setSize("Large")
              .isCheese()
              .isMushroom()
              .build();
  ```
  - Extremely readable! We know exactly what we are adding to our Pizza.

---

## Why this pattern is needed
1. **Solves the Telescoping Constructor anti-pattern:** Prevents having multiple constructors with various permutations of parameters.
2. **Improves Readability:** Self-documenting code. You see the method name (e.g., `setSize()`, `setEmail()`) right next to the value.
3. **Immutability:** Once the object is built, it can be made read-only.
4. **Step-by-Step Construction:** Allows building the object in stages or pausing construction until some data is fetched.

---

## Main idea of Builder Pattern
The pattern usually has 2 main parts:

### 1) Product
- The complex object we want to build.
- Usually has private or public members representing all settings.
- Example:
  - `Pizza` (contains size, cheese, paneer, mushroom, etc.)
  - `User` (contains Name, Email, Phone, Address, Bio, etc.)

### 2) Builder
- A separate class that mirrors the fields of the Product.
- Contains setter-like methods that return a reference to the Builder itself (`Builder&`).
- Contains a `build()` method that compiles and returns the final Product object.
- Example:
  - `PizzaBuilder`
  - `UserBuilder`

---

## Real-life example
Think of buying a **Subway Sandwich**:
- You first select the bread size (6-inch or footlong).
- Then you choose toppings: cheese, lettuce, tomatoes, olives, jalapenos, etc.
- You can say *"add cheese, add olives, no tomatoes, no jalapenos"*.
- The sandwich maker adds them one by one.
- Finally, they wrap it and give it to you (this is the `build()` step).
- The sandwich maker is the **Builder**, and the sandwich is the **Product**.

---

## Method Chaining (Fluent Interface)
To chain methods like `.setSize("Large").isCheese()`, each builder method must:
1. Modify the internal product instance.
2. Return a reference to the builder itself using `return *this;`.

```cpp
class ProductBuilder {
private:
    Product p;
public:
    ProductBuilder& setX(int val) {
        p.x = val;
        return *this; // Return reference to this builder
    }
    Product build() {
        return p;
    }
};
```

---

## File-by-file explanation

### `BuilderExample.cpp`
- **Topic:** Pizza Customization.
- **Product:** `Pizza` class with attributes:
  - `string size;`
  - `bool cheese;`
  - `bool paneer;`
  - `bool mushroom;`
- **Builder:** `PizzaBuilder`
  - `setSize(string)`
  - `isCheese()` (sets cheese = true)
  - `isPaneer()` (sets paneer = true)
  - `isMushroom()` (sets mushroom = true)
  - `build()` (returns Pizza object)
- **Main Flow:**
  - `Pizza p1 = PizzaBuilder().setSize("Large").isCheese().isPaneer().isMushroom().build();`

---

### `CodingTask1.cpp`
- **Topic:** User Profile Generation.
- **Product:** `User` class with attributes:
  - `string Name;`
  - `string Email;`
  - `long long int Phone;`
  - `string Address;`
  - `string Bio;`
- **Builder:** `UserBuilder`
  - `setName(string)`
  - `setEmail(string)`
  - `setPhone(long long int)`
  - `setAddress(string)`
  - `setBio(string)`
  - `build()` (returns User object)
- **Main Flow:**
  - Creates a `User` object by calling fluent setters:
    `UserBuilder().setName(...).setPhone(...).setEmail(...).setAddress(...).setBio(...).build();`

---

## How to write Builder Pattern step by step

### Step 1: Create the target Product Class
```cpp
class Profile {
public:
    string name;
    int age;
    string job;
};
```

### Step 2: Create the Builder Class
Define the builder with an instance of the Product as a private member.
```cpp
class ProfileBuilder {
private:
    Profile p;
public:
    ProfileBuilder& setName(string name) {
        p.name = name;
        return *this;
    }
    ProfileBuilder& setAge(int age) {
        p.age = age;
        return *this;
    }
    ProfileBuilder& setJob(string job) {
        p.job = job;
        return *this;
    }
    Profile build() {
        return p;
    }
};
```

### Step 3: Instantiate with Method Chaining in `main()`
```cpp
int main() {
    Profile user = ProfileBuilder()
                    .setName("Alice")
                    .setAge(25)
                    .setJob("Developer")
                    .build();
    return 0;
}
```

---

## Builder Pattern vs Factory Pattern
- **Factory Pattern:** Used when we want to create one of several related objects *without* knowing their exact subclass. The creation happens in one single step.
  - *Analogy:* Ordering a meal combo from a menu (e.g., Combo A, Combo B).
- **Builder Pattern:** Used when we want to construct a single complex object *step-by-step* by customizing its parts.
  - *Analogy:* Building your own sandwich topping-by-topping.

---

## Common mistakes / gotchas
- **Forgetting `.build()`:** If you don't call `.build()` at the end, you will get a `Builder` object instead of the actual `Product` object.
- **Returning by Value instead of Reference:** If your builder methods return `Builder` instead of `Builder&`, it will create copy after copy of the builder object at every step, which is highly inefficient and loses modifications if you are not careful. Always return `*this` by reference (`Builder&`).
- **Direct access:** In clean low-level designs, product fields should ideally be private, and only the Builder (often declared as a `friend` class or nested inside the Product) should be allowed to modify them. In these practice files, fields are kept public for simplicity.

---

## Summary
The **Builder Design Pattern** separates the construction of a complex object from its representation, allowing the same construction process to create different representations. It uses a **fluent interface** via method chaining to make construction readable and safe.
