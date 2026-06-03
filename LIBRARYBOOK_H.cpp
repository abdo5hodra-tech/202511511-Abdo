#include "LibraryBook.h"
#include <iomanip>
#include <ctime>
#include <sstream>

// Default constructor
LibraryBook::LibraryBook() {
    bookID = 0;
    title = "";
    author = "";
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed = false;
    borrowDate = "";
    cout << "Default constructor called for book ID: " << bookID << endl;
}

// Parameterized constructor
LibraryBook::LibraryBook(int id, string t, string a) {
    bookID = id;
    title = t;
    author = a;
    borrowerName = "";
    daysBorrowed = 0;
    isBorrowed = false;
    borrowDate = "";
    cout << "Parameterized constructor called for book: " << title << endl;
}

// Destructor
LibraryBook::~LibraryBook() {
    cout << "Destructor called for book: " << title << " (ID: " << bookID << ")" << endl;
}

// Getters implementation
int LibraryBook::getBookID() const { return bookID; }
string LibraryBook::getTitle() const { return title; }
string LibraryBook::getAuthor() const { return author; }
string LibraryBook::getBorrowerName() const { return borrowerName; }
int LibraryBook::getDaysBorrowed() const { return daysBorrowed; }
bool LibraryBook::getBorrowStatus() const { return isBorrowed; }
string LibraryBook::getBorrowDate() const { return borrowDate; }

// Setters implementation
void LibraryBook::setBookID(int id) { bookID = id; }
void LibraryBook::setTitle(string t) { title = t; }
void LibraryBook::setAuthor(string a) { author = a; }
void LibraryBook::setBorrowerName(string name) { borrowerName = name; }
void LibraryBook::setDaysBorrowed(int days) { daysBorrowed = days; }
void LibraryBook::setBorrowStatus(bool status) { isBorrowed = status; }
void LibraryBook::setBorrowDate(string date) { borrowDate = date; }

// Borrow book method
void LibraryBook::borrowBook(string borrower, string date) {
    if (!isBorrowed) {
        borrowerName = borrower;
        borrowDate = date;
        isBorrowed = true;
        cout << "\n✓ Book borrowed successfully!" << endl;
        cout << "  Borrower: " << borrowerName << endl;
        cout << "  Borrow date: " << borrowDate << endl;
    } else {
        cout << "\n✗ Book is already borrowed by " << borrowerName << endl;
    }
}

// Return book method
void LibraryBook::returnBook() {
    if (isBorrowed) {
        borrowerName = "";
        borrowDate = "";
        isBorrowed = false;
        cout << "\n✓ Book returned successfully!" << endl;
    } else {
        cout << "\n✗ Book was not borrowed!" << endl;
    }
}

// Calculate overdue days (assuming 14 days allowed)
int LibraryBook::calculateOverdueDays(string currentDate, int allowedDays) const {
    if (!isBorrowed) return 0;
    
    // Simple date calculation (assuming format YYYY-MM-DD)
    int borrowYear, borrowMonth, borrowDay;
    int currentYear, currentMonth, currentDay;
    
    sscanf(borrowDate.c_str(), "%d-%d-%d", &borrowYear, &borrowMonth, &borrowDay);
    sscanf(currentDate.c_str(), "%d-%d-%d", &currentYear, &currentMonth, &currentDay);
    
    // Convert to days since epoch (simplified)
    int borrowDays = borrowYear * 365 + borrowMonth * 30 + borrowDay;
    int currentDays = currentYear * 365 + currentMonth * 30 + currentDay;
    
    int daysOut = currentDays - borrowDays;
    int overdueDays = (daysOut > allowedDays) ? (daysOut - allowedDays) : 0;
    
    return overdueDays;
}

// Calculate fine (500 RWF per day overdue)
double LibraryBook::calculateFine(int overdueDays) const {
    const double FINE_PER_DAY = 500.0;
    return overdueDays * FINE_PER_DAY;
}

// Display book information
void LibraryBook::displayBookInfo() const {
    cout << left << setw(10) << bookID 
         << setw(25) << title 
         << setw(20) << author 
         << setw(20) << (isBorrowed ? borrowerName : "Available")
         << setw(15) << (isBorrowed ? borrowDate : "N/A") << endl;
}