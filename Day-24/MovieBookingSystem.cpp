/*
================================================================================
              MOVIE TICKET BOOKING SYSTEM (Day 24 LLD)
================================================================================
OOP & LLD Concepts Demonstrated:

1. Encapsulation:
   - All member variables are private, exposed only via getters/setters.

2. Inheritance & Polymorphism (Strategy Pattern for Payment):
   - Payment is an abstract base class with a pure virtual processPayment().
   - CardPayment, UPIPayment, WalletPayment each implement it differently.
   - BookingService only talks to Payment* — it never cares which type it is.

3. Composition:
   - Screen owns its Seats (seats are destroyed with the screen).

4. Aggregation:
   - Theater holds pointers to Screens (screens can exist independently).
   - Show holds pointers to Seats (seats exist on the Screen, not inside Show).

5. Association:
   - Booking knows about Customer, Show, and Seats.
   - Ticket knows about Booking.

6. Factory Pattern:
   - PaymentFactory creates the right Payment subclass based on a string input.

7. SOLID Principles:
   - SRP: Each class has one job.
   - OCP: Add new payment type by creating a new class, not editing existing ones.
   - LSP: CardPayment, UPIPayment, WalletPayment can replace Payment* safely.
   - ISP: Separate services for Booking, Payment, Notification.
   - DIP: BookingService depends on Payment* abstraction, not concrete types.

8. Concurrency Note:
   - In a real system, bookSeat() must be inside a mutex lock to prevent
     two threads from booking the same seat simultaneously.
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

// Type of seat — Normal or Premium (Premium costs more)
enum class SeatType {
    NORMAL,
    PREMIUM
};

// Status of a booking
enum class BookingStatus {
    PENDING,
    CONFIRMED,
    CANCELLED
};

// Payment completion status
enum class PaymentStatus {
    PENDING,
    SUCCESS,
    FAILED
};

// Helper: convert SeatType to string for display
inline string seatTypeToString(SeatType t) {
    return (t == SeatType::NORMAL) ? "Normal" : "Premium";
}

// Helper: convert BookingStatus to string for display
inline string bookingStatusToString(BookingStatus s) {
    switch (s) {
        case BookingStatus::PENDING:   return "PENDING";
        case BookingStatus::CONFIRMED: return "CONFIRMED";
        case BookingStatus::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}

// Helper: convert PaymentStatus to string
inline string paymentStatusToString(PaymentStatus s) {
    switch (s) {
        case PaymentStatus::PENDING: return "PENDING";
        case PaymentStatus::SUCCESS: return "SUCCESS";
        case PaymentStatus::FAILED:  return "FAILED";
    }
    return "UNKNOWN";
}


// ============================================================
//  MOVIE
//  Responsibility: Store movie details. Nothing else.
//  SRP: only movie info lives here.
// ============================================================
class Movie {
private:
    string movieId;
    string title;
    string genre;
    int    durationMinutes;   // duration of the film in minutes
    string language;
    double rating;            // IMDb-style rating (0.0 to 10.0)

public:
    Movie(string id, string title, string genre, int duration,
          string language, double rating)
        : movieId(id), title(title), genre(genre),
          durationMinutes(duration), language(language), rating(rating) {}

    string getMovieId()      const { return movieId; }
    string getTitle()        const { return title; }
    string getGenre()        const { return genre; }
    int    getDuration()     const { return durationMinutes; }
    string getLanguage()     const { return language; }
    double getRating()       const { return rating; }

    void displayInfo() const {
        cout << "[Movie] " << title << " | Genre: " << genre
             << " | Language: " << language
             << " | Duration: " << durationMinutes << " mins"
             << " | Rating: " << rating << "\n";
    }
};


// ============================================================
//  SEAT
//  Responsibility: Represent one physical seat. Track if it is booked.
//  Composition: Seat belongs to Screen. If Screen is gone, Seat is gone.
// ============================================================
class Seat {
private:
    string   seatId;
    string   seatNumber;   // e.g. "A1", "B3"
    SeatType seatType;
    bool     isBooked;     // false = available, true = booked
    double   price;        // price for this seat

public:
    Seat(string id, string number, SeatType type, double price)
        : seatId(id), seatNumber(number), seatType(type),
          isBooked(false), price(price) {}

    string   getSeatId()     const { return seatId; }
    string   getSeatNumber() const { return seatNumber; }
    SeatType getSeatType()   const { return seatType; }
    double   getPrice()      const { return price; }
    bool     isAvailable()   const { return !isBooked; }

    // Mark seat as booked. Returns false if already booked.
    // In a real system, this block would be inside a mutex lock.
    bool bookSeat() {
        if (isBooked) {
            cout << "[Seat] Seat " << seatNumber << " is already booked.\n";
            return false;
        }
        isBooked = true;
        cout << "[Seat] Seat " << seatNumber << " (" << seatTypeToString(seatType)
             << ") has been reserved.\n";
        return true;
    }

    // Release a seat (used on cancellation)
    void releaseSeat() {
        if (!isBooked) {
            cout << "[Seat] Seat " << seatNumber << " was not booked.\n";
            return;
        }
        isBooked = false;
        cout << "[Seat] Seat " << seatNumber << " has been released.\n";
    }

    void displayInfo() const {
        cout << "  Seat " << seatNumber
             << " | Type: " << seatTypeToString(seatType)
             << " | Price: Rs." << price
             << " | " << (isBooked ? "BOOKED" : "AVAILABLE") << "\n";
    }
};


// ============================================================
//  SCREEN
//  Responsibility: Manage seats and host shows.
//  Composition with Seat: Screen owns its seats, deletes them on destruction.
// ============================================================
class Screen {
private:
    string          screenId;
    int             screenNumber;
    vector<Seat*>   seats;    // Screen owns these, it deletes them

public:
    Screen(string id, int number)
        : screenId(id), screenNumber(number) {}

    // Clean up all seats when the screen is destroyed (Composition)
    ~Screen() {
        for (Seat* seat : seats) {
            delete seat;
        }
    }

    // Disable copy to prevent double deletion
    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    void addSeat(Seat* seat) {
        seats.push_back(seat);
    }

    string         getScreenId()     const { return screenId; }
    int            getScreenNumber() const { return screenNumber; }
    vector<Seat*>& getSeats()              { return seats; }

    // Return only seats that are currently available
    vector<Seat*> getAvailableSeats() const {
        vector<Seat*> available;
        for (Seat* seat : seats) {
            if (seat->isAvailable()) {
                available.push_back(seat);
            }
        }
        return available;
    }

    void displaySeats() const {
        cout << "[Screen " << screenNumber << "] Seat layout:\n";
        for (Seat* seat : seats) {
            seat->displayInfo();
        }
    }
};


// ============================================================
//  THEATER
//  Responsibility: Represent a physical cinema with multiple screens.
//  Aggregation with Screen: Theater holds screen pointers but
//  does not own them (in a real system they could come from a DB).
//  For this demo the theater deletes them for simplicity.
// ============================================================
class Theater {
private:
    string          theaterId;
    string          theaterName;
    string          location;
    vector<Screen*> screens;

public:
    Theater(string id, string name, string location)
        : theaterId(id), theaterName(name), location(location) {}

    // Cleans up screens (owner in this demo)
    ~Theater() {
        for (Screen* screen : screens) {
            delete screen;
        }
    }

    Theater(const Theater&) = delete;
    Theater& operator=(const Theater&) = delete;

    void addScreen(Screen* screen) {
        screens.push_back(screen);
    }

    string          getTheaterId()   const { return theaterId; }
    string          getTheaterName() const { return theaterName; }
    string          getLocation()    const { return location; }
    vector<Screen*> getScreens()     const { return screens; }

    void displayInfo() const {
        cout << "[Theater] " << theaterName << " | Location: " << location
             << " | Screens: " << screens.size() << "\n";
    }
};


// ============================================================
//  SHOW
//  Responsibility: Represent one specific screening of a movie.
//  One show = one movie + one screen + one time slot.
//  Association: Show knows Movie and Screen, but does not own them.
// ============================================================
class Show {
private:
    string  showId;
    Movie*  movie;     // not owned, just a reference
    Screen* screen;    // not owned, just a reference
    string  startTime; // e.g. "10:00 AM"
    string  endTime;   // e.g. "12:30 PM"

public:
    Show(string id, Movie* movie, Screen* screen,
         string startTime, string endTime)
        : showId(id), movie(movie), screen(screen),
          startTime(startTime), endTime(endTime) {}

    string  getShowId()    const { return showId; }
    Movie*  getMovie()     const { return movie; }
    Screen* getScreen()    const { return screen; }
    string  getStartTime() const { return startTime; }
    string  getEndTime()   const { return endTime; }

    // Delegates to screen — the seat data lives on the screen
    vector<Seat*> getAvailableSeats() const {
        return screen->getAvailableSeats();
    }

    void displayInfo() const {
        cout << "[Show] ID: " << showId
             << " | Movie: " << movie->getTitle()
             << " | Screen: " << screen->getScreenNumber()
             << " | Time: " << startTime << " - " << endTime << "\n";
    }
};


// ============================================================
//  CUSTOMER
//  Responsibility: Hold customer identity information.
//  SRP: This class does not do booking logic.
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
//  PAYMENT (Abstract Base Class — Strategy Pattern)
//  Responsibility: Define the interface for all payment methods.
//  OCP: Add new payment type without changing BookingService.
//  DIP: BookingService uses Payment*, never the concrete type.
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

    // Every subclass must implement its own payment processing logic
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


// ============================================================
//  CARD PAYMENT
//  LSP: Can replace any Payment* without breaking the system.
// ============================================================
class CardPayment : public Payment {
private:
    string cardNumber;
    string cardHolderName;

public:
    CardPayment(string paymentId, double amount,
                string cardNumber, string cardHolderName)
        : Payment(paymentId, amount),
          cardNumber(cardNumber), cardHolderName(cardHolderName) {}

    // Simulate card payment: in real life, call a payment gateway API
    bool processPayment() override {
        cout << "[CardPayment] Processing card payment for " << cardHolderName
             << " | Card ending in: " << cardNumber.substr(cardNumber.size() - 4)
             << " | Amount: Rs." << amount << "\n";
        // Assume payment always succeeds in this demo
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[CardPayment] Payment successful.\n";
        return true;
    }
};


// ============================================================
//  UPI PAYMENT
// ============================================================
class UPIPayment : public Payment {
private:
    string upiId;  // e.g. "user@upi"

public:
    UPIPayment(string paymentId, double amount, string upiId)
        : Payment(paymentId, amount), upiId(upiId) {}

    bool processPayment() override {
        cout << "[UPIPayment] Sending payment request to UPI ID: " << upiId
             << " | Amount: Rs." << amount << "\n";
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[UPIPayment] Payment successful.\n";
        return true;
    }
};


// ============================================================
//  WALLET PAYMENT
// ============================================================
class WalletPayment : public Payment {
private:
    string walletId;
    double walletBalance;

public:
    WalletPayment(string paymentId, double amount,
                  string walletId, double walletBalance)
        : Payment(paymentId, amount),
          walletId(walletId), walletBalance(walletBalance) {}

    bool processPayment() override {
        cout << "[WalletPayment] Wallet ID: " << walletId
             << " | Balance: Rs." << walletBalance
             << " | Required: Rs." << amount << "\n";
        if (walletBalance < amount) {
            paymentStatus = PaymentStatus::FAILED;
            cout << "[WalletPayment] Insufficient balance. Payment failed.\n";
            return false;
        }
        walletBalance -= amount;
        paymentStatus = PaymentStatus::SUCCESS;
        cout << "[WalletPayment] Payment successful. Remaining balance: Rs."
             << walletBalance << "\n";
        return true;
    }
};


// ============================================================
//  PAYMENT FACTORY (Factory Pattern)
//  Responsibility: Create Payment objects based on payment type string.
//  The caller never uses 'new CardPayment' directly.
//  Adding a new payment type = add one more case here only.
// ============================================================
class PaymentFactory {
public:
    // Returns a heap-allocated Payment* — caller must delete it.
    static Payment* createPayment(const string& type, const string& paymentId,
                                  double amount,
                                  const string& detail1 = "",
                                  const string& detail2 = "",
                                  double extra = 0.0) {
        if (type == "CARD") {
            // detail1 = cardNumber, detail2 = cardHolderName
            return new CardPayment(paymentId, amount, detail1, detail2);
        } else if (type == "UPI") {
            // detail1 = upiId
            return new UPIPayment(paymentId, amount, detail1);
        } else if (type == "WALLET") {
            // detail1 = walletId, extra = walletBalance
            return new WalletPayment(paymentId, amount, detail1, extra);
        }
        throw invalid_argument("Unknown payment type: " + type);
    }
};


// ============================================================
//  BOOKING
//  Responsibility: Hold the reservation details.
//  Association: knows Customer, Show, Seats — does not own them.
// ============================================================
class Booking {
private:
    string          bookingId;
    Customer*       customer;       // who booked
    Show*           show;           // which show
    vector<Seat*>   bookedSeats;    // which seats were picked
    BookingStatus   bookingStatus;
    double          totalAmount;    // sum of seat prices

public:
    Booking(string id, Customer* customer, Show* show,
            vector<Seat*> seats)
        : bookingId(id), customer(customer), show(show),
          bookedSeats(seats), bookingStatus(BookingStatus::PENDING),
          totalAmount(0.0) {
        // Calculate total from seat prices
        for (Seat* seat : bookedSeats) {
            totalAmount += seat->getPrice();
        }
    }

    string        getBookingId()     const { return bookingId; }
    Customer*     getCustomer()      const { return customer; }
    Show*         getShow()          const { return show; }
    vector<Seat*> getBookedSeats()   const { return bookedSeats; }
    BookingStatus getBookingStatus() const { return bookingStatus; }
    double        getTotalAmount()   const { return totalAmount; }

    void confirmBooking() {
        bookingStatus = BookingStatus::CONFIRMED;
        cout << "[Booking] Booking " << bookingId << " CONFIRMED.\n";
    }

    // On cancel: release all seats so others can book them
    void cancelBooking() {
        if (bookingStatus == BookingStatus::CANCELLED) {
            cout << "[Booking] Booking " << bookingId << " is already cancelled.\n";
            return;
        }
        bookingStatus = BookingStatus::CANCELLED;
        for (Seat* seat : bookedSeats) {
            seat->releaseSeat();
        }
        cout << "[Booking] Booking " << bookingId << " CANCELLED.\n";
    }

    void displayInfo() const {
        cout << "[Booking] ID: " << bookingId
             << " | Customer: " << customer->getName()
             << " | Show: " << show->getShowId()
             << " | Seats: ";
        for (Seat* seat : bookedSeats) {
            cout << seat->getSeatNumber() << " ";
        }
        cout << "| Amount: Rs." << totalAmount
             << " | Status: " << bookingStatusToString(bookingStatus) << "\n";
    }
};


// ============================================================
//  TICKET
//  Responsibility: Represent the confirmation after payment succeeds.
//  A Ticket is generated only after a booking is confirmed.
//  Association: knows Booking (does not own it).
// ============================================================
class Ticket {
private:
    string    ticketId;
    Booking*  booking;    // associated booking record
    string    issueTime;  // when ticket was generated

public:
    Ticket(string id, Booking* booking, string issueTime)
        : ticketId(id), booking(booking), issueTime(issueTime) {}

    string   getTicketId()  const { return ticketId; }
    Booking* getBooking()   const { return booking; }
    string   getIssueTime() const { return issueTime; }

    void displayTicket() const {
        cout << "\n========== TICKET ==========\n";
        cout << "Ticket ID  : " << ticketId << "\n";
        cout << "Issued At  : " << issueTime << "\n";
        cout << "Customer   : " << booking->getCustomer()->getName() << "\n";
        cout << "Movie      : " << booking->getShow()->getMovie()->getTitle() << "\n";
        cout << "Show Time  : " << booking->getShow()->getStartTime()
             << " - " << booking->getShow()->getEndTime() << "\n";
        cout << "Screen     : " << booking->getShow()->getScreen()->getScreenNumber() << "\n";
        cout << "Seats      : ";
        for (Seat* seat : booking->getBookedSeats()) {
            cout << seat->getSeatNumber() << "(" << seatTypeToString(seat->getSeatType()) << ") ";
        }
        cout << "\nTotal Paid : Rs." << booking->getTotalAmount() << "\n";
        cout << "============================\n";
    }
};


// ============================================================
//  NOTIFICATION SERVICE
//  Responsibility: Send messages to the customer.
//  SRP: Only notification logic lives here. No booking or payment logic.
// ============================================================
class NotificationService {
public:
    void sendBookingConfirmation(const Customer* customer,
                                 const Ticket* ticket) {
        cout << "[Notification] SMS sent to " << customer->getPhone()
             << " — Booking confirmed! Ticket ID: "
             << ticket->getTicketId() << "\n";
        cout << "[Notification] Email sent to " << customer->getEmail()
             << " — Your ticket is ready.\n";
    }

    void sendCancellationNotification(const Customer* customer,
                                      const string& bookingId) {
        cout << "[Notification] SMS sent to " << customer->getPhone()
             << " — Booking " << bookingId << " has been cancelled.\n";
        cout << "[Notification] Refund will be processed within 5-7 days.\n";
    }
};


// ============================================================
//  PAYMENT SERVICE
//  Responsibility: Execute payment and refund logic.
//  SRP: Only payment-related orchestration lives here.
//  DIP: Works with Payment* (abstraction), not concrete types.
// ============================================================
class PaymentService {
public:
    // Processes payment and returns true if successful
    bool processPayment(Payment* payment) {
        cout << "[PaymentService] Initiating payment...\n";
        bool success = payment->processPayment();
        payment->displayStatus();
        return success;
    }

    void refundPayment(const string& bookingId, double amount) {
        cout << "[PaymentService] Refund of Rs." << amount
             << " initiated for booking " << bookingId << "\n";
    }
};


// ============================================================
//  BOOKING SERVICE
//  Responsibility: Orchestrate the full booking flow.
//  SRP: Coordinates booking creation, payment, ticket generation.
//  DIP: Uses Payment* abstraction — does not know the concrete type.
// ============================================================
class BookingService {
private:
    int                 bookingCounter;
    int                 ticketCounter;
    NotificationService notificationService;
    PaymentService      paymentService;

public:
    BookingService() : bookingCounter(1), ticketCounter(1) {}

    // Check if all requested seats are still available
    bool checkSeatAvailability(const vector<Seat*>& seats) {
        for (Seat* seat : seats) {
            if (!seat->isAvailable()) {
                cout << "[BookingService] Seat " << seat->getSeatNumber()
                     << " is not available.\n";
                return false;
            }
        }
        return true;
    }

    // Full booking flow:
    // 1. Check seats  2. Reserve seats  3. Create booking
    // 4. Process payment  5. Confirm or cancel  6. Issue ticket  7. Notify
    Ticket* createBooking(Customer* customer, Show* show,
                          vector<Seat*> requestedSeats, Payment* payment) {
        cout << "\n--- Booking started for " << customer->getName() << " ---\n";

        // Step 1: Availability check
        // In a real system, this check + step 2 should be inside a mutex lock
        if (!checkSeatAvailability(requestedSeats)) {
            cout << "[BookingService] Cannot proceed. Some seats are unavailable.\n";
            return nullptr;
        }

        // Step 2: Temporarily reserve seats
        for (Seat* seat : requestedSeats) {
            seat->bookSeat();
        }

        // Step 3: Create booking record
        string bookingId = "BKG" + to_string(bookingCounter++);
        Booking* booking = new Booking(bookingId, customer, show, requestedSeats);

        // Step 4: Process payment
        bool paymentSuccess = paymentService.processPayment(payment);

        if (!paymentSuccess) {
            // Payment failed: cancel and release seats
            booking->cancelBooking();
            notificationService.sendCancellationNotification(customer, bookingId);
            delete booking;
            return nullptr;
        }

        // Step 5: Confirm booking
        booking->confirmBooking();
        booking->displayInfo();

        // Step 6: Generate ticket
        string ticketId = "TKT" + to_string(ticketCounter++);
        Ticket* ticket = new Ticket(ticketId, booking, "2026-06-13 10:30 AM");

        // Step 7: Send notification
        notificationService.sendBookingConfirmation(customer, ticket);

        return ticket;
    }

    // Cancel an existing confirmed booking
    void cancelBooking(Booking* booking, Payment* originalPayment) {
        cout << "\n--- Cancellation started for booking "
             << booking->getBookingId() << " ---\n";
        booking->cancelBooking();
        paymentService.refundPayment(booking->getBookingId(),
                                     booking->getTotalAmount());
        notificationService.sendCancellationNotification(
            booking->getCustomer(), booking->getBookingId());
    }
};


// ============================================================
//  DRIVER CODE (main)
//  Demonstrates the full booking flow from setup to ticket.
// ============================================================
int main() {

    // --- Setup: Create Movie ---
    Movie movie1("M001", "Interstellar", "Sci-Fi", 169, "English", 8.7);
    movie1.displayInfo();

    // --- Setup: Create Theater, Screen, Seats ---
    Theater theater("T001", "PVR Cinemas", "Mumbai");
    Screen* screen1 = new Screen("S001", 1);

    // Add seats to screen (Composition: screen owns these seats)
    screen1->addSeat(new Seat("ST001", "A1", SeatType::NORMAL,  200.0));
    screen1->addSeat(new Seat("ST002", "A2", SeatType::NORMAL,  200.0));
    screen1->addSeat(new Seat("ST003", "B1", SeatType::PREMIUM, 350.0));
    screen1->addSeat(new Seat("ST004", "B2", SeatType::PREMIUM, 350.0));

    theater.addScreen(screen1);
    theater.displayInfo();

    cout << "\n";
    screen1->displaySeats();

    // --- Setup: Create Show ---
    Show show1("SH001", &movie1, screen1, "10:00 AM", "12:49 PM");
    show1.displayInfo();

    // --- Setup: Create Customer ---
    Customer customer1("C001", "Shashwat", "shashwat@email.com", "9876543210");
    customer1.displayInfo();

    // --- Show available seats ---
    cout << "\nAvailable seats for Show " << show1.getShowId() << ":\n";
    vector<Seat*> available = show1.getAvailableSeats();
    for (Seat* seat : available) {
        seat->displayInfo();
    }

    // --- Customer selects seats A1 and B1 ---
    vector<Seat*> selectedSeats;
    for (Seat* seat : screen1->getSeats()) {
        if (seat->getSeatNumber() == "A1" || seat->getSeatNumber() == "B1") {
            selectedSeats.push_back(seat);
        }
    }

    // --- Choose payment method via Factory Pattern ---
    // Using UPI payment here
    Payment* payment = PaymentFactory::createPayment(
        "UPI", "PAY001", 550.0, "shashwat@upi");

    // --- Create booking via BookingService ---
    BookingService bookingService;
    Ticket* ticket = bookingService.createBooking(
        &customer1, &show1, selectedSeats, payment);

    // --- Display the generated ticket ---
    if (ticket != nullptr) {
        ticket->displayTicket();
    }

    // --- Show updated seat availability ---
    cout << "\nRemaining available seats after booking:\n";
    vector<Seat*> remaining = show1.getAvailableSeats();
    if (remaining.empty()) {
        cout << "  No seats available.\n";
    } else {
        for (Seat* seat : remaining) {
            seat->displayInfo();
        }
    }

    // --- Demonstrate Wallet Payment with insufficient balance ---
    cout << "\n\n--- Second Customer trying Wallet Payment (low balance) ---\n";
    Customer customer2("C002", "Rahul", "rahul@email.com", "9998887776");
    customer2.displayInfo();

    // Try to book seat A2 with a wallet that has only Rs.100
    Payment* walletPayment = PaymentFactory::createPayment(
        "WALLET", "PAY002", 200.0, "rahul_wallet", "", 100.0);

    vector<Seat*> seatForRahul;
    for (Seat* seat : screen1->getSeats()) {
        if (seat->getSeatNumber() == "A2") {
            seatForRahul.push_back(seat);
        }
    }

    Ticket* ticket2 = bookingService.createBooking(
        &customer2, &show1, seatForRahul, walletPayment);

    if (ticket2 == nullptr) {
        cout << "[Main] Booking failed for Rahul due to insufficient wallet balance.\n";
    }

    // --- Demonstrate Card Payment ---
    cout << "\n\n--- Rahul tries again with Card Payment ---\n";
    Payment* cardPayment = PaymentFactory::createPayment(
        "CARD", "PAY003", 200.0, "4111111111111111", "Rahul Sharma");

    Ticket* ticket3 = bookingService.createBooking(
        &customer2, &show1, seatForRahul, cardPayment);

    if (ticket3 != nullptr) {
        ticket3->displayTicket();
    }

    // --- Clean up heap allocations ---
    delete payment;
    delete walletPayment;
    delete cardPayment;
    // Tickets and Bookings are kept alive for brevity in this demo
    // In production, use smart pointers (shared_ptr/unique_ptr)
    if (ticket)  { delete ticket->getBooking(); delete ticket; }
    if (ticket3) { delete ticket3->getBooking(); delete ticket3; }

    return 0;
}
