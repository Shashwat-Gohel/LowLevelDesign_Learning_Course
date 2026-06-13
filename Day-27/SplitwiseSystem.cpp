/*
================================================================================
              SPLITWISE - EXPENSE SHARING SYSTEM (Day 27 LLD)
================================================================================
OOP & LLD Concepts Demonstrated:

1. Encapsulation:
   - All member variables are private, exposed only via getters.

2. Inheritance & Polymorphism (Strategy Pattern for Split):
   - Split is an abstract base class with a pure virtual calculateSplit().
   - EqualSplit, ExactSplit, PercentageSplit each implement their own logic.
   - ExpenseService only calls split->calculateSplit(total, n) — it never
     cares which concrete split type it is.

3. Composition:
   - Expense owns its vector<Split*>. When Expense is destroyed, splits go too.

4. Aggregation:
   - Group holds User* and Expense* — they can exist independently.

5. Association:
   - Split knows which User it belongs to (but does not own the User).
   - Expense knows which User paid (paidBy), does not own the User.

6. SOLID Principles:
   - SRP: User, Group, Expense, Split, BalanceSheet each have one job.
   - OCP: Add PercentageSplit without changing Expense or ExpenseService.
   - LSP: EqualSplit*, ExactSplit* can replace Split* safely.
   - ISP: Split only has calculateSplit(). No mixed responsibilities.
   - DIP: ExpenseService works with Split* abstraction.

7. Concurrency Note:
   - BalanceSheet updates must be inside a mutex lock to prevent
     two expense additions from overwriting each other simultaneously.
================================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <numeric>
#include <iomanip>

using namespace std;

// ============================================================
//  USER
//  Responsibility: Store user identity information only.
// ============================================================
class User {
private:
    string userId;
    string name;
    string email;

public:
    User(string id, string name, string email)
        : userId(id), name(name), email(email) {}

    string getUserId() const { return userId; }
    string getName()   const { return name; }
    string getEmail()  const { return email; }

    void displayInfo() const {
        cout << "[User] " << name << " | Email: " << email << "\n";
    }
};


// ============================================================
//  SPLIT (Abstract Base — Strategy Pattern)
//  Responsibility: Define how much one user owes in an expense.
//  Each concrete split type computes the share differently.
// ============================================================
class Split {
protected:
    User*  user;       // which user this split applies to (not owned)
    double splitAmount; // the computed amount this user owes

public:
    Split(User* user) : user(user), splitAmount(0.0) {}

    virtual ~Split() = default;

    // Concrete classes implement this to set splitAmount
    virtual void calculateSplit(double totalAmount, int totalParticipants) = 0;

    User*  getUser()        const { return user; }
    double getSplitAmount() const { return splitAmount; }
};


// ============================================================
//  EQUAL SPLIT
//  Each participant pays: totalAmount / n
// ============================================================
class EqualSplit : public Split {
public:
    EqualSplit(User* user) : Split(user) {}

    void calculateSplit(double totalAmount, int totalParticipants) override {
        splitAmount = totalAmount / totalParticipants;
    }
};


// ============================================================
//  EXACT SPLIT
//  Each participant pays a specific pre-defined amount.
//  Caller must set the exact amount at construction.
//  The sum of all exact splits must equal total (validation is caller's job).
// ============================================================
class ExactSplit : public Split {
public:
    ExactSplit(User* user, double exactAmount) : Split(user) {
        splitAmount = exactAmount;  // set directly
    }

    // For ExactSplit, calculateSplit is a no-op — amount was set at creation
    void calculateSplit(double /*totalAmount*/, int /*n*/) override {
        // amount already set in constructor
    }
};


// ============================================================
//  PERCENTAGE SPLIT
//  Each participant pays: totalAmount * percentage / 100
//  Sum of all percentages must equal 100 (caller's responsibility).
// ============================================================
class PercentageSplit : public Split {
private:
    double percentage;  // e.g. 50.0 means this user pays 50%

public:
    PercentageSplit(User* user, double percentage)
        : Split(user), percentage(percentage) {}

    void calculateSplit(double totalAmount, int /*n*/) override {
        splitAmount = totalAmount * percentage / 100.0;
    }

    double getPercentage() const { return percentage; }
};


// ============================================================
//  EXPENSE
//  Responsibility: Store one shared expense and the split list.
//  Composition with Split: Expense owns the Split objects.
//  Association: knows who paid (paidBy), does not own the User.
// ============================================================
class Expense {
private:
    string         expenseId;
    string         description;
    double         totalAmount;
    User*          paidBy;        // who actually paid the bill (not owned)
    vector<Split*> splits;        // owned: destroyed with expense

public:
    Expense(string id, string description, double amount, User* paidBy)
        : expenseId(id), description(description),
          totalAmount(amount), paidBy(paidBy) {}

    // Clean up split objects (Composition)
    ~Expense() {
        for (Split* split : splits) delete split;
    }

    // Disable copy to prevent double deletion of splits
    Expense(const Expense&) = delete;
    Expense& operator=(const Expense&) = delete;

    void addSplit(Split* split) {
        splits.push_back(split);
    }

    // Call calculateSplit() on every split object
    void calculateSplits() {
        int n = static_cast<int>(splits.size());
        for (Split* split : splits) {
            split->calculateSplit(totalAmount, n);
        }
    }

    string         getExpenseId()   const { return expenseId; }
    string         getDescription() const { return description; }
    double         getTotalAmount() const { return totalAmount; }
    User*          getPaidBy()      const { return paidBy; }
    vector<Split*> getSplits()      const { return splits; }

    void displayInfo() const {
        cout << "[Expense] " << description
             << " | Total: Rs." << totalAmount
             << " | Paid by: " << paidBy->getName() << "\n";
        for (Split* split : splits) {
            cout << "  " << split->getUser()->getName()
                 << " owes Rs." << fixed << setprecision(2)
                 << split->getSplitAmount() << "\n";
        }
    }
};


// ============================================================
//  BALANCE SHEET
//  Responsibility: Track net balance between every pair of users.
//  balance[A][B] = positive means A owes B that amount.
//  balance[A][B] = negative means B owes A that amount.
//
//  In a real system, BalanceSheet updates use a mutex lock.
// ============================================================
class BalanceSheet {
private:
    // balance[userId_A][userId_B] = amount A owes B
    unordered_map<string, unordered_map<string, double>> balance;

public:
    // Called after each expense: ower owes payer
    void updateBalance(User* ower, User* payer, double amount) {
        if (ower->getUserId() == payer->getUserId()) return;  // skip self
        balance[ower->getUserId()][payer->getUserId()] += amount;
    }

    // Settle: ower pays payer
    void settle(User* ower, User* payer, double amount) {
        balance[ower->getUserId()][payer->getUserId()] -= amount;
        cout << "[BalanceSheet] " << ower->getName() << " settled Rs."
             << amount << " with " << payer->getName() << "\n";
    }

    // Net balance: positive = you owe, negative = you are owed
    double getBalance(User* from, User* to) const {
        auto it1 = balance.find(from->getUserId());
        if (it1 == balance.end()) return 0.0;
        auto it2 = it1->second.find(to->getUserId());
        if (it2 == it1->second.end()) return 0.0;
        return it2->second;
    }

    void displayAllBalances(const vector<User*>& users) const {
        cout << "\n--- Balance Summary ---\n";
        for (User* from : users) {
            for (User* to : users) {
                if (from->getUserId() == to->getUserId()) continue;
                double amt = getBalance(from, to);
                if (amt > 0.001) {
                    cout << "  " << from->getName() << " owes "
                         << to->getName() << " Rs."
                         << fixed << setprecision(2) << amt << "\n";
                }
            }
        }
        cout << "-----------------------\n";
    }
};


// ============================================================
//  GROUP
//  Responsibility: Manage members and expenses.
//  Aggregation: holds User* and Expense* — they can exist independently.
// ============================================================
class Group {
private:
    string          groupId;
    string          groupName;
    vector<User*>   members;    // aggregation: not owned
    vector<Expense*> expenses;  // aggregation: not owned (owned by ExpenseService)

public:
    Group(string id, string name) : groupId(id), groupName(name) {}

    void addMember(User* user) {
        members.push_back(user);
        cout << "[Group] " << user->getName() << " added to group "
             << groupName << "\n";
    }

    void addExpense(Expense* expense) {
        expenses.push_back(expense);
    }

    string          getGroupId()   const { return groupId; }
    string          getGroupName() const { return groupName; }
    vector<User*>   getMembers()   const { return members; }
    vector<Expense*> getExpenses() const { return expenses; }

    void displayInfo() const {
        cout << "[Group] " << groupName << " | Members: ";
        for (User* u : members) cout << u->getName() << " ";
        cout << "\n";
    }
};


// ============================================================
//  EXPENSE SERVICE
//  Responsibility: Create expenses, calculate splits, update balances.
//  SRP: Only expense management logic lives here.
// ============================================================
class ExpenseService {
private:
    BalanceSheet    balanceSheet;
    int             expenseCounter;
    vector<Expense*> allExpenses;   // owns all expenses

public:
    ExpenseService() : expenseCounter(1) {}

    ~ExpenseService() {
        for (Expense* e : allExpenses) delete e;
    }

    // Add an expense to a group with a pre-built list of Split objects
    // The caller builds the splits according to the type they choose
    Expense* addExpense(Group* group, const string& description,
                        double totalAmount, User* paidBy,
                        vector<Split*> splits) {
        cout << "\n--- Adding expense: " << description
             << " | Rs." << totalAmount
             << " | Paid by: " << paidBy->getName() << " ---\n";

        string expenseId = "EXP" + to_string(expenseCounter++);
        Expense* expense = new Expense(expenseId, description, totalAmount, paidBy);
        allExpenses.push_back(expense);

        // Add splits to expense
        for (Split* split : splits) {
            expense->addSplit(split);
        }

        // Calculate the actual split amounts
        expense->calculateSplits();
        expense->displayInfo();

        // Update balance sheet: each non-payer owes the payer
        for (Split* split : expense->getSplits()) {
            if (split->getUser()->getUserId() != paidBy->getUserId()) {
                balanceSheet.updateBalance(split->getUser(), paidBy,
                                           split->getSplitAmount());
            }
        }

        // Add to group record
        group->addExpense(expense);
        return expense;
    }

    void settleUp(User* ower, User* payer, double amount) {
        balanceSheet.settle(ower, payer, amount);
    }

    void showBalances(const vector<User*>& users) const {
        balanceSheet.displayAllBalances(users);
    }

    double getBalance(User* from, User* to) const {
        return balanceSheet.getBalance(from, to);
    }
};


// ============================================================
//  DRIVER CODE (main)
//  Demonstrates: group creation, equal split, exact split,
//  percentage split, balance view, and settlement.
// ============================================================
int main() {

    // --- Create Users ---
    User alice("U001", "Alice", "alice@email.com");
    User bob  ("U002", "Bob",   "bob@email.com");
    User charlie("U003", "Charlie", "charlie@email.com");

    alice.displayInfo();
    bob.displayInfo();
    charlie.displayInfo();

    // --- Create Group ---
    Group tripGroup("G001", "Goa Trip");
    tripGroup.addMember(&alice);
    tripGroup.addMember(&bob);
    tripGroup.addMember(&charlie);
    tripGroup.displayInfo();

    // --- Expense Service ---
    ExpenseService service;
    vector<User*> allUsers = {&alice, &bob, &charlie};

    // === Expense 1: Hotel bill — Equal Split ===
    // Alice pays Rs.3000. Split equally: each owes Rs.1000.
    {
        vector<Split*> splits = {
            new EqualSplit(&alice),
            new EqualSplit(&bob),
            new EqualSplit(&charlie)
        };
        service.addExpense(&tripGroup, "Hotel Bill", 3000.0, &alice, splits);
    }
    // Balance after: Bob owes Alice 1000, Charlie owes Alice 1000

    // === Expense 2: Dinner — Exact Split ===
    // Bob pays Rs.1200. Alice owes 500, Bob owes 400, Charlie owes 300.
    {
        vector<Split*> splits = {
            new ExactSplit(&alice,   500.0),
            new ExactSplit(&bob,     400.0),  // Bob gets credit of 400 (his own share)
            new ExactSplit(&charlie, 300.0)
        };
        service.addExpense(&tripGroup, "Dinner", 1200.0, &bob, splits);
    }
    // Balance after: Alice owes Bob 500, Charlie owes Bob 300

    // === Expense 3: Taxi — Percentage Split ===
    // Charlie pays Rs.600. Alice 50%, Bob 30%, Charlie 20%.
    {
        vector<Split*> splits = {
            new PercentageSplit(&alice,   50.0),  // Rs.300
            new PercentageSplit(&bob,     30.0),  // Rs.180
            new PercentageSplit(&charlie, 20.0)   // Rs.120 (Charlie's own share)
        };
        service.addExpense(&tripGroup, "Taxi", 600.0, &charlie, splits);
    }

    // --- Show all balances ---
    service.showBalances(allUsers);

    // --- Bob settles Rs.300 with Charlie ---
    cout << "\n";
    service.settleUp(&bob, &charlie, 300.0);
    service.showBalances(allUsers);

    return 0;
}
