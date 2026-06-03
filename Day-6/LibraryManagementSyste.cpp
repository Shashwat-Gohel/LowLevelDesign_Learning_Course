#include <iostream>
#include <vector>
using namespace std;

class Book {
private:
    int bookId;
    string title;

public:
    Book(int id, string t) {
        bookId = id;
        title = t;
    }

    void display() {
        cout << "Book ID: " << bookId
             << ", Title: " << title << endl;
    }
};

class Member {
private:
    int memberId;
    string name;

public:
    Member(int id, string n) {
        memberId = id;
        name = n;
    }

    // Association with Book
    void borrowBook(Book* book) {
        cout << name << " borrowed: ";
        book->display();
    }

    void display() {
        cout << "Member ID: " << memberId
             << ", Name: " << name << endl;
    }
};

class Library; // Forward declaration

class Librarian {
private:
    int librarianId;
    string name;

public:
    Librarian(int id, string n) {
        librarianId = id;
        name = n;
    }

    // Association with Library
    void manageLibrary() {
        cout << name << " is managing the library." << endl;
    }
};

class Library {
private:
    string libraryName;

    // Aggregation
    vector<Book*> books;

    // Aggregation
    vector<Member*> members;

public:
    Library(string name) {
        libraryName = name;
    }

    void addBook(Book* book) {
        books.push_back(book);
    }

    void addMember(Member* member) {
        members.push_back(member);
    }

    void displayBooks() {
        cout << "\nBooks in Library:\n";
        for (Book* book : books) {
            book->display();
        }
    }

    void displayMembers() {
        cout << "\nLibrary Members:\n";
        for (Member* member : members) {
            member->display();
        }
    }
};

int main() {

    // Objects created independently
    Book b1(101, "Harry Potter");
    Book b2(102, "Atomic Habits");

    Member m1(1, "Shashwat");
    Member m2(2, "Rahul");

    Librarian l1(11, "Mr. Sharma");

    Library lib("Central Library");

    lib.addBook(&b1);
    lib.addBook(&b2);

    lib.addMember(&m1);
    lib.addMember(&m2);

    lib.displayBooks();
    lib.displayMembers();

    m1.borrowBook(&b1);

    l1.manageLibrary();

    return 0;
}