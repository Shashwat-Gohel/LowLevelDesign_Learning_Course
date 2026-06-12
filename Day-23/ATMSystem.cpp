/*
================================================================================
                    ATM SYSTEM IMPLEMENTATION (Day 23 LLD - SDE-1)
================================================================================
OOP & LLD Core Concepts Implemented:
1. Inheritance:
   - Base class 'BankAccount' and derived class 'SavingsAccount'.
2. Encapsulation:
   - State variables are private/protected and modified via clean methods.
3. Composition:
   - 'ATM' class contains a list of 'Transaction' objects (Composition) and 
     temporarily aggregates an inserted 'Card'.
================================================================================
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// BankAccount Base Class
class BankAccount {
protected:
    string accountNumber;
    double balance;
    string accountHolderName;

public:
    // Default constructor for base class
    BankAccount() {
        accountNumber = "";
        balance = 0.0;
        accountHolderName = "";
    }

    // Parameterized constructor
    BankAccount(string accNum, double bal, string holderName) {
        accountNumber = accNum;
        balance = bal;
        accountHolderName = holderName;
    }

    virtual ~BankAccount() = default;

    virtual void deposit(double amount) {
        balance = balance + amount;
        cout << "Deposited $" << amount << ". New Balance: $" << balance << "\n";
    }

    virtual bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance in Account!\n";
            return false;
        }
        balance = balance - amount;
        cout << "Withdrew $" << amount << ". New Balance: $" << balance << "\n";
        return true;
    }

    double getBalance() {
        return balance;
    }

    string getAccountNumber() {
        return accountNumber;
    }

    string getHolderName() {
        return accountHolderName;
    }
};

// Derived SavingsAccount
class SavingsAccount : public BankAccount {
public:
    // Simplest derived constructor syntax assigning to protected base fields in the body
    SavingsAccount(string accNum, double bal, string holderName) {
        accountNumber = accNum;
        balance = bal;
        accountHolderName = holderName;
    }
};

// Card representation linked to a BankAccount
class Card {
private:
    string cardNumber;
    int pin;
    BankAccount* linkedAccount;

public:
    Card(string cardNum, int pinCode, BankAccount* account) {
        cardNumber = cardNum;
        pin = pinCode;
        linkedAccount = account;
    }

    bool validatePIN(int inputPin) {
        if (pin == inputPin) {
            return true;
        }
        return false;
    }

    BankAccount* getLinkedAccount() {
        return linkedAccount;
    }

    string getCardNumber() {
        return cardNumber;
    }
};

// Transaction details tracker
class Transaction {
private:
    string transactionId;
    string type;
    double amount;

public:
    Transaction(string id, string t, double amt) {
        transactionId = id;
        type = t;
        amount = amt;
    }

    void printDetails() {
        cout << "Transaction [" << transactionId << "] - Type: " << type << ", Amount: $" << amount << "\n";
    }
};

// ATM Controller Class (Handles card session, hardware states, and ledger)
class ATM {
private:
    string atmId;
    double cashAvailable;
    Card* insertedCard;
    bool isAuthenticated;
    vector<Transaction> transactionHistory;

public:
    ATM(string id, double initialCash) {
        atmId = id;
        cashAvailable = initialCash;
        insertedCard = nullptr;
        isAuthenticated = false;
    }

    void insertCard(Card* card) {
        if (insertedCard != nullptr) {
            cout << "A card is already inserted in the ATM!\n";
            return;
        }
        insertedCard = card;
        isAuthenticated = false;
        cout << "Card inserted successfully: " << card->getCardNumber() << "\n";
    }

    bool enterPIN(int pin) {
        if (insertedCard == nullptr) {
            cout << "Please insert card first!\n";
            return false;
        }
        if (insertedCard->validatePIN(pin)) {
            isAuthenticated = true;
            cout << "PIN verification successful. Access granted.\n";
            return true;
        } else {
            cout << "Invalid PIN! Access denied.\n";
            return false;
        }
    }

    void checkBalance() {
        if (insertedCard == nullptr || !isAuthenticated) {
            cout << "Authentication required!\n";
            return;
        }
        BankAccount* account = insertedCard->getLinkedAccount();
        cout << "Account Balance: $" << account->getBalance() << "\n";
        transactionHistory.push_back(Transaction("TX100", "Inquiry", 0));
    }

    void withdraw(double amount) {
        if (insertedCard == nullptr || !isAuthenticated) {
            cout << "Authentication required!\n";
            return;
        }
        if (amount > cashAvailable) {
            cout << "ATM has insufficient cash to dispense!\n";
            return;
        }

        BankAccount* account = insertedCard->getLinkedAccount();
        if (account->withdraw(amount)) {
            cashAvailable = cashAvailable - amount;
            cout << "ATM dispensed: $" << amount << "\n";
            transactionHistory.push_back(Transaction("TX101", "Withdrawal", amount));
        }
    }

    void deposit(double amount) {
        if (insertedCard == nullptr || !isAuthenticated) {
            cout << "Authentication required!\n";
            return;
        }
        BankAccount* account = insertedCard->getLinkedAccount();
        account->deposit(amount);
        cashAvailable = cashAvailable + amount;
        cout << "ATM accepted deposit: $" << amount << "\n";
        transactionHistory.push_back(Transaction("TX102", "Deposit", amount));
    }

    void ejectCard() {
        if (insertedCard == nullptr) {
            cout << "No card inside the ATM!\n";
            return;
        }
        cout << "Card ejected: " << insertedCard->getCardNumber() << "\n";
        insertedCard = nullptr;
        isAuthenticated = false;
    }

    void printReceipt() {
        cout << "\n--- ATM Session Transaction Summary ---\n";
        for (size_t i = 0; i < transactionHistory.size(); i++) {
            transactionHistory[i].printDetails();
        }
        cout << "Remaining ATM Cash: $" << cashAvailable << "\n";
        cout << "----------------------------------------\n";
    }
};

// Simple Simulation Driver
int main() {
    cout << "===== ATM SYSTEM INITIALIZATION =====\n";

    // 1. Create a Savings Bank Account
    SavingsAccount userAccount("SA-12345", 5000.0, "Alice Smith");

    // 2. Create a Card linked to the account
    Card userCard("4321-8765-1111-2222", 1234, &userAccount);

    // 3. Initialize the ATM
    ATM myAtm("ATM-001", 10000.0);

    // 4. Run the user interactions
    myAtm.insertCard(&userCard);
    
    // Enter wrong PIN first
    myAtm.enterPIN(9999);

    // Enter correct PIN
    if (myAtm.enterPIN(1234)) {
        myAtm.checkBalance();
        myAtm.withdraw(2000.0);
        myAtm.deposit(500.0);
        myAtm.checkBalance();
    }

    myAtm.ejectCard();
    myAtm.printReceipt();

    return 0;
}
