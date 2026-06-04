#include <iostream>
using namespace std;

// Parent Contract
class Payment
{
public:
    virtual void processPayment() = 0;
    virtual ~Payment() = default;
};

// UPI Payment
class UPIpayment : public Payment
{
public:
    void processPayment() override
    {
        cout << "UPI Payment Processed" << endl;
    }
};

// Card Payment
class CardPayment : public Payment
{
public:
    void processPayment() override
    {
        cout << "Card Payment Processed" << endl;
    }
};

// Wallet Payment
class WalletPayment : public Payment
{
public:
    void processPayment() override
    {
        cout << "Wallet Payment Processed" << endl;
    }
};

// Test Payment (for testing purposes)
class MockPayment : public Payment
{
public:
    void processPayment() override
    {
        cout << "Mock Payment Processed" << endl;
    }
};
int main()
{
    Payment* p1 = new UPIpayment();
    Payment* p2 = new CardPayment();
    Payment* p3 = new WalletPayment();
    Payment* p4 = new MockPayment();
    p1->processPayment();
    p2->processPayment();
    p3->processPayment();
    p4->processPayment();
    return 0;
}