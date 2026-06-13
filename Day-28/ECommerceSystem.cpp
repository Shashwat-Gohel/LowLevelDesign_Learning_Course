/*
================================================================================
              E-COMMERCE SYSTEM (Day 28 LLD) — Amazon / Flipkart
================================================================================
OOP & LLD Concepts Demonstrated:

1. Encapsulation:
   - All member variables are private, exposed only via getters/setters.

2. Inheritance (Product hierarchy):
   - Product is the abstract base class.
   - Electronics, Clothing, Grocery extend it with category-specific fields.

3. Inheritance & Polymorphism (Strategy Pattern for Payment):
   - Payment is abstract with a pure virtual processPayment().
   - CardPayment, UPIPayment, WalletPayment each implement their own logic.
   - OrderService only calls payment->processPayment().

4. Singleton Pattern (Inventory):
   - Only one Inventory instance exists for the whole application.
   - This prevents stock inconsistency across multiple objects.
   - Private constructor + static getInstance() enforces this.

5. Factory Pattern (Product creation):
   - ProductFactory::createProduct("ELECTRONICS", ...) returns the right subclass.
   - OrderService never does new Electronics(...) directly.

6. Composition:
   - CartItem is tightly tied to Cart — it has no meaning outside a cart.

7. Aggregation:
   - Cart holds Product* (products exist independently of the cart).
   - Order holds Product* (products exist even after the order).

8. SOLID Principles:
   - SRP: Product, Cart, Order, Inventory, Payment each have one job.
   - OCP: Add NetBanking payment without touching OrderService.
   - LSP: Electronics*, Clothing* can replace Product* safely.
   - ISP: Inventory only manages stock. Cart only manages cart items.
   - DIP: OrderService uses Payment* and Inventory interface, not concretes.

9. Concurrency Note:
   - Inventory.updateStock() must be inside a mutex lock to prevent
     two orders from reading "1 item left" and both succeeding.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <stdexcept>

using namespace std;

// ============================================================
//  ENUMS
// ============================================================

enum class OrderStatus {
    PLACED,
    PAYMENT_CONFIRMED,
    SHIPPED,
    DELIVERED,
    CANCELLED
};

enum class PaymentStatus {
    PENDING,
    SUCCESS,
    FAILED
};

inline string orderStatusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::PLACED:             return "PLACED";
        case OrderStatus::PAYMENT_CONFIRMED:  return "PAYMENT_CONFIRMED";
        case OrderStatus::SHIPPED:            return "SHIPPED";
        case OrderStatus::DELIVERED:          return "DELIVERED";
        case OrderStatus::CANCELLED:          return "CANCELLED";
    }
    return "UNKNOWN";
}

inline string paymentStatusToString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::PENDING: return "PENDING";
        case PaymentStatus::SUCCESS: return "SUCCESS";
        case PaymentStatus::FAILED:  return "FAILED";
    }
    return "UNKNOWN";
}


// ============================================================
//  INVENTORY (Singleton Pattern)
//  Responsibility: Track stock count for all products.
//  Singleton: There is exactly one inventory for the whole system.
//
//  Why Singleton here?
//  If two separate Inventory objects exist, one could say "5 units left"
//  and another could say "0 units left" for the same product. That is a bug.
//  The Singleton ensures everyone reads and writes the same stock data.
//
//  In a real system, updateStock() uses a mutex lock for thread safety.
// ============================================================
class Inventory {
private:
    unordered_map<string, int> stock;   // productId -> quantity

    Inventory() {}  // private: no one can do new Inventory()

public:
    // Delete copy constructor and assignment to prevent a second copy
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    // The only way to get the Inventory object.
    // Created once on first call. Thread-safe in C++11 and later.
    static Inventory& getInstance() {
        static Inventory instance;
        return instance;
    }

    void setStock(const string& productId, int qty) {
        stock[productId] = qty;
        cout << "[Inventory] Product " << productId
             << " stock set to " << qty << "\n";
    }

    int getStock(const string& productId) const {
        auto it = stock.find(productId);
        return (it != stock.end()) ? it->second : 0;
    }

    // In a real system: wrap this in a mutex lock
    bool updateStock(const string& productId, int delta) {
        int current = getStock(productId);
        if (current + delta < 0) {
            cout << "[Inventory] Not enough stock for product "
                 << productId << ". Available: " << current << "\n";
            return false;
        }
        stock[productId] = current + delta;
        cout << "[Inventory] Product " << productId
             << " stock updated to " << stock[productId] << "\n";
        return true;
    }

    void displayStock(const string& productId) const {
        cout << "[Inventory] Product " << productId
             << " stock: " << getStock(productId) << "\n";
    }
};


// ============================================================
//  PRODUCT (Abstract Base)
//  Responsibility: Store common product information.
//  Subclasses add category-specific fields.
// ============================================================
class Product {
protected:
    string productId;
    string name;
    double price;
    string category;

public:
    Product(string id, string name, double price, string category)
        : productId(id), name(name), price(price), category(category) {}

    virtual ~Product() = default;

    string getProductId() const { return productId; }
    string getName()      const { return name; }
    double getPrice()     const { return price; }
    string getCategory()  const { return category; }

    virtual void displayInfo() const {
        cout << "[Product] " << name << " | Category: " << category
             << " | Price: Rs." << price
             << " | Stock: " << Inventory::getInstance().getStock(productId) << "\n";
    }
};

class Electronics : public Product {
private:
    int warrantyMonths;  // category-specific field

public:
    Electronics(string id, string name, double price, int warrantyMonths)
        : Product(id, name, price, "Electronics"),
          warrantyMonths(warrantyMonths) {}

    int getWarrantyMonths() const { return warrantyMonths; }

    void displayInfo() const override {
        cout << "[Electronics] " << name << " | Price: Rs." << price
             << " | Warranty: " << warrantyMonths << " months"
             << " | Stock: " << Inventory::getInstance().getStock(productId) << "\n";
    }
};

class Clothing : public Product {
private:
    string size;   // category-specific field: S, M, L, XL

public:
    Clothing(string id, string name, double price, string size)
        : Product(id, name, price, "Clothing"), size(size) {}

    string getSize() const { return size; }

    void displayInfo() const override {
        cout << "[Clothing] " << name << " | Price: Rs." << price
             << " | Size: " << size
             << " | Stock: " << Inventory::getInstance().getStock(productId) << "\n";
    }
};

class Grocery : public Product {
private:
    string expiryDate;  // category-specific field

public:
    Grocery(string id, string name, double price, string expiryDate)
        : Product(id, name, price, "Grocery"), expiryDate(expiryDate) {}

    string getExpiryDate() const { return expiryDate; }

    void displayInfo() const override {
        cout << "[Grocery] " << name << " | Price: Rs." << price
             << " | Expiry: " << expiryDate
             << " | Stock: " << Inventory::getInstance().getStock(productId) << "\n";
    }
};


// ============================================================
//  PRODUCT FACTORY (Factory Pattern)
//  Responsibility: Create Product subclass objects by type string.
//  OrderService never does new Electronics(...) directly.
// ============================================================
class ProductFactory {
public:
    static Product* createProduct(const string& type, const string& id,
                                  const string& name, double price,
                                  const string& extraParam = "") {
        if (type == "ELECTRONICS") {
            int warranty = extraParam.empty() ? 12 : stoi(extraParam);
            return new Electronics(id, name, price, warranty);
        }
        if (type == "CLOTHING") {
            return new Clothing(id, name, price, extraParam.empty() ? "M" : extraParam);
        }
        if (type == "GROCERY") {
            return new Grocery(id, name, price, extraParam.empty() ? "N/A" : extraParam);
        }
        throw invalid_argument("Unknown product type: " + type);
    }
};


// ============================================================
//  CUSTOMER
//  Responsibility: Store customer identity info.
//  SRP: Does not contain order or payment logic.
// ============================================================
class Customer {
private:
    string customerId;
    string name;
    string email;
    string phone;

public:
    Customer(string id, string name, string email, string phone)
        : customerId(id), name(name), email(email), phone(phone) {}

    string getCustomerId() const { return customerId; }
    string getName()       const { return name; }
    string getEmail()      const { return email; }
    string getPhone()      const { return phone; }

    void displayInfo() const {
        cout << "[Customer] " << name << " | Email: " << email
             << " | Phone: " << phone << "\n";
    }
};


// ============================================================
//  CART ITEM (Composition with Cart)
//  Represents one line in the cart: product + quantity chosen.
//  CartItem has no meaning outside a cart.
// ============================================================
struct CartItem {
    Product* product;  // not owned
    int      quantity;
    CartItem(Product* p, int qty) : product(p), quantity(qty) {}
};


// ============================================================
//  CART
//  Responsibility: Manage the list of items a customer wants to buy.
//  Composition: owns CartItems.
//  Aggregation: holds Product* references (products exist outside cart).
// ============================================================
class Cart {
private:
    string           cartId;
    Customer*        customer;       // not owned
    vector<CartItem> items;

public:
    Cart(string id, Customer* customer) : cartId(id), customer(customer) {}

    string    getCartId()  const { return cartId; }
    Customer* getCustomer() const { return customer; }

    void addProduct(Product* product, int quantity = 1) {
        // If product already in cart, increase quantity
        for (CartItem& item : items) {
            if (item.product->getProductId() == product->getProductId()) {
                item.quantity += quantity;
                cout << "[Cart] Quantity of " << product->getName()
                     << " updated to " << item.quantity << "\n";
                return;
            }
        }
        items.push_back(CartItem(product, quantity));
        cout << "[Cart] " << product->getName()
             << " (qty: " << quantity << ") added to cart.\n";
    }

    void removeProduct(const string& productId) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->product->getProductId() == productId) {
                cout << "[Cart] " << it->product->getName() << " removed from cart.\n";
                items.erase(it);
                return;
            }
        }
        cout << "[Cart] Product " << productId << " not found in cart.\n";
    }

    double getTotal() const {
        double total = 0.0;
        for (const CartItem& item : items) {
            total += item.product->getPrice() * item.quantity;
        }
        return total;
    }

    const vector<CartItem>& getItems() const { return items; }

    bool isEmpty() const { return items.empty(); }

    void displayCart() const {
        cout << "[Cart] Items for " << customer->getName() << ":\n";
        for (const CartItem& item : items) {
            cout << "  " << item.product->getName()
                 << " x" << item.quantity
                 << " = Rs." << (item.product->getPrice() * item.quantity) << "\n";
        }
        cout << "  Total: Rs." << getTotal() << "\n";
    }
};


// ============================================================
//  ORDER
//  Responsibility: Represent a confirmed purchase and track its status.
//  Association: knows Customer, CartItems — does not own the products.
// ============================================================
class Order {
private:
    string           orderId;
    Customer*        customer;
    vector<CartItem> orderedItems;
    double           totalAmount;
    OrderStatus      orderStatus;

public:
    Order(string id, Customer* customer, vector<CartItem> items, double total)
        : orderId(id), customer(customer), orderedItems(items),
          totalAmount(total), orderStatus(OrderStatus::PLACED) {}

    string      getOrderId()      const { return orderId; }
    Customer*   getCustomer()     const { return customer; }
    double      getTotalAmount()  const { return totalAmount; }
    OrderStatus getOrderStatus()  const { return orderStatus; }
    const vector<CartItem>& getOrderedItems() const { return orderedItems; }

    void confirmPayment() {
        orderStatus = OrderStatus::PAYMENT_CONFIRMED;
        cout << "[Order] " << orderId << " payment confirmed.\n";
    }

    void ship() {
        orderStatus = OrderStatus::SHIPPED;
        cout << "[Order] " << orderId << " shipped.\n";
    }

    void deliver() {
        orderStatus = OrderStatus::DELIVERED;
        cout << "[Order] " << orderId << " delivered.\n";
    }

    // On cancel: restore stock for all items
    void cancel() {
        if (orderStatus == OrderStatus::DELIVERED ||
            orderStatus == OrderStatus::CANCELLED) {
            cout << "[Order] Cannot cancel order " << orderId
                 << " in status: " << orderStatusToString(orderStatus) << "\n";
            return;
        }
        for (const CartItem& item : orderedItems) {
            Inventory::getInstance().updateStock(
                item.product->getProductId(), +item.quantity);
        }
        orderStatus = OrderStatus::CANCELLED;
        cout << "[Order] " << orderId << " CANCELLED. Stock restored.\n";
    }

    void displayInfo() const {
        cout << "[Order] ID: " << orderId
             << " | Customer: " << customer->getName()
             << " | Total: Rs." << totalAmount
             << " | Status: " << orderStatusToString(orderStatus) << "\n";
        for (const CartItem& item : orderedItems) {
            cout << "  " << item.product->getName()
                 << " x" << item.quantity << "\n";
        }
    }
};


// ============================================================
//  PAYMENT (Abstract Base — Strategy Pattern)
//  DIP: OrderService uses Payment* abstraction.
// ============================================================
class Payment {
protected:
    string        paymentId;
    double        amount;
    PaymentStatus paymentStatus;

public:
    Payment(string id, double amount)
        : paymentId(id), amount(amount), paymentStatus(PaymentStatus::PENDING) {}

    virtual ~Payment() = default;

    virtual bool processPayment() = 0;

    string        getPaymentId()     const { return paymentId; }
    double        getAmount()        const { return amount; }
    PaymentStatus getPaymentStatus() const { return paymentStatus; }

    void displayStatus() const {
        cout << "[Payment] ID: " << paymentId
             << " | Amount: Rs." << amount
             << " | Status: " << paymentStatusToString(paymentStatus) << "\n";
    }
};

class CardPayment : public Payment {
private:
    string cardNumber;
    string cardHolder;

public:
    CardPayment(string id, double amount, string cardNumber, string cardHolder)
        : Payment(id, amount), cardNumber(cardNumber), cardHolder(cardHolder) {}

    bool processPayment() override {
        cout << "[CardPayment] Charging card ending in "
             << cardNumber.substr(cardNumber.size() - 4)
             << " | Rs." << amount << " | Holder: " << cardHolder << "\n";
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[CardPayment] Payment successful.\n";
        return true;
    }
};

class UPIPayment : public Payment {
private:
    string upiId;

public:
    UPIPayment(string id, double amount, string upiId)
        : Payment(id, amount), upiId(upiId) {}

    bool processPayment() override {
        cout << "[UPIPayment] Sending Rs." << amount
             << " to UPI ID: " << upiId << "\n";
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[UPIPayment] Payment successful.\n";
        return true;
    }
};

class WalletPayment : public Payment {
private:
    string walletId;
    double balance;

public:
    WalletPayment(string id, double amount, string walletId, double balance)
        : Payment(id, amount), walletId(walletId), balance(balance) {}

    bool processPayment() override {
        cout << "[WalletPayment] Wallet " << walletId
             << " | Balance: Rs." << balance
             << " | Required: Rs." << amount << "\n";
        if (balance < amount) {
            paymentStatus = PaymentStatus::FAILED;
            cout << "[WalletPayment] Insufficient balance. Payment FAILED.\n";
            return false;
        }
        balance -= amount;
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[WalletPayment] Payment successful. Remaining: Rs." << balance << "\n";
        return true;
    }
};


// ============================================================
//  ORDER SERVICE
//  Responsibility: Orchestrate the checkout flow.
//  SRP: Only order creation and management logic.
//  DIP: Uses Payment* and Inventory interface (no concrete types).
// ============================================================
class OrderService {
private:
    int orderCounter;
    vector<Order*> allOrders;   // owns all orders

public:
    OrderService() : orderCounter(1) {}

    ~OrderService() {
        for (Order* order : allOrders) delete order;
    }

    // Checkout: check stock, reduce stock, create order, process payment
    Order* placeOrder(Cart& cart, Payment* payment) {
        cout << "\n--- Checkout for " << cart.getCustomer()->getName() << " ---\n";

        if (cart.isEmpty()) {
            cout << "[OrderService] Cart is empty. Cannot place order.\n";
            return nullptr;
        }

        cart.displayCart();

        // Step 1: Check stock for all items in cart
        // In a real system: this check + update is inside a mutex lock
        Inventory& inv = Inventory::getInstance();
        for (const CartItem& item : cart.getItems()) {
            if (inv.getStock(item.product->getProductId()) < item.quantity) {
                cout << "[OrderService] Insufficient stock for: "
                     << item.product->getName() << "\n";
                return nullptr;
            }
        }

        // Step 2: Reduce stock for all items (temporary hold)
        for (const CartItem& item : cart.getItems()) {
            inv.updateStock(item.product->getProductId(), -item.quantity);
        }

        // Step 3: Create order with status PLACED
        double total = cart.getTotal();
        string orderId = "ORD" + to_string(orderCounter++);
        Order* order = new Order(orderId, cart.getCustomer(),
                                 cart.getItems(), total);
        allOrders.push_back(order);
        cout << "[OrderService] Order " << orderId << " created.\n";

        // Step 4: Process payment
        cout << "[OrderService] Processing payment of Rs." << total << "\n";
        bool paymentOk = payment->processPayment();
        payment->displayStatus();

        if (!paymentOk) {
            // Payment failed: cancel order and restore stock
            cout << "[OrderService] Payment failed. Cancelling order.\n";
            order->cancel();   // restores stock internally
            return nullptr;
        }

        // Step 5: Confirm order
        order->confirmPayment();
        order->displayInfo();

        return order;
    }

    void cancelOrder(Order* order) {
        cout << "\n--- Cancelling order " << order->getOrderId() << " ---\n";
        order->cancel();
    }
};


// ============================================================
//  DRIVER CODE (main)
//  Demonstrates: product browsing, cart, checkout (success + failure),
//  order cancellation, singleton inventory, payment strategies.
// ============================================================
int main() {

    // --- Setup products using Factory ---
    Product* phone  = ProductFactory::createProduct("ELECTRONICS", "P001", "Samsung Galaxy S24", 79999.0, "12");
    Product* shirt  = ProductFactory::createProduct("CLOTHING",    "P002", "Cotton T-Shirt",       799.0,  "L");
    Product* rice   = ProductFactory::createProduct("GROCERY",     "P003", "Basmati Rice 5kg",     450.0,  "2027-12-31");

    // --- Set stock in Singleton Inventory ---
    Inventory& inv = Inventory::getInstance();
    inv.setStock("P001", 5);   // 5 phones
    inv.setStock("P002", 10);  // 10 shirts
    inv.setStock("P003", 20);  // 20 rice bags

    cout << "\n--- Available Products ---\n";
    phone->displayInfo();
    shirt->displayInfo();
    rice->displayInfo();

    // --- Create Customers ---
    Customer customer1("C001", "Shashwat", "shashwat@email.com", "9876543210");
    Customer customer2("C002", "Priya",    "priya@email.com",    "9998887776");

    customer1.displayInfo();
    customer2.displayInfo();

    // --- Setup OrderService ---
    OrderService orderService;

    // === Scenario 1: Shashwat buys a phone and a shirt — UPI payment ===
    {
        Cart cart("CART001", &customer1);
        cart.addProduct(phone, 1);
        cart.addProduct(shirt, 2);

        UPIPayment upi("PAY001", cart.getTotal(), "shashwat@upi");
        Order* order = orderService.placeOrder(cart, &upi);

        if (order) {
            cout << "\nOrder placed successfully!\n";
            order->ship();
            order->deliver();
        }
    }

    // --- Check stock after first order ---
    cout << "\n--- Stock after Scenario 1 ---\n";
    inv.displayStock("P001");
    inv.displayStock("P002");

    // === Scenario 2: Priya buys rice — Card payment ===
    {
        Cart cart("CART002", &customer2);
        cart.addProduct(rice, 3);

        CardPayment card("PAY002", cart.getTotal(), "4111222233334444", "Priya Sharma");
        Order* order = orderService.placeOrder(cart, &card);

        if (order) {
            cout << "\nOrder placed. Priya can track delivery.\n";
        }
    }

    // === Scenario 3: Wallet payment with insufficient balance ===
    {
        cout << "\n--- Scenario 3: Wallet with low balance ---\n";
        Cart cart("CART003", &customer1);
        cart.addProduct(phone, 2);   // 2 phones = Rs.159998

        // Wallet has only Rs.1000 — payment will fail
        WalletPayment wallet("PAY003", cart.getTotal(), "shashwat_wallet", 1000.0);
        Order* order = orderService.placeOrder(cart, &wallet);

        if (order == nullptr) {
            cout << "[Main] Order failed due to insufficient wallet balance.\n";
        }
    }

    // --- Check stock after scenario 3 (should be restored) ---
    cout << "\n--- Stock after Scenario 3 (stock should be restored) ---\n";
    inv.displayStock("P001");

    // === Scenario 4: Order cancellation ===
    {
        cout << "\n--- Scenario 4: Order + Cancel ---\n";
        Cart cart("CART004", &customer2);
        cart.addProduct(shirt, 1);

        UPIPayment upi("PAY004", cart.getTotal(), "priya@upi");
        Order* order = orderService.placeOrder(cart, &upi);

        if (order) {
            orderService.cancelOrder(order);
        }
    }

    cout << "\n--- Final stock levels ---\n";
    inv.displayStock("P001");
    inv.displayStock("P002");
    inv.displayStock("P003");

    // Clean up products (created on heap via factory)
    delete phone;
    delete shirt;
    delete rice;

    return 0;
}
