#include "Functions.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>

using namespace std;

// Get current date as string
string getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    
    string date = to_string(1900 + ltm->tm_year) + "-" +
                  to_string(1 + ltm->tm_mon) + "-" +
                  to_string(ltm->tm_mday);
    return date;
}

// Add new book
void addBook(LibraryBook books[], int &bookCount) {
    if (bookCount >= MAX_BOOKS) {
        cout << "\n✗ Library is full! Cannot add more books." << endl;
        return;
    }
    
    int id;
    string title, author;
    
    cout << "\n--- Add New Book ---" << endl;
    cout << "Enter Book ID: ";
    cin >> id;
    
    // Check if ID already exists
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBookID() == id) {
            cout << "✗ Book with ID " << id << " already exists!" << endl;
            return;
        }
    }
    
    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, title);
    cout << "Enter Book Author: ";
    getline(cin, author);
    
    books[bookCount] = LibraryBook(id, title, author);
    bookCount++;
    
    cout << "\n✓ Book added successfully!" << endl;
    cout << "  Total books in library: " << bookCount << endl;
}

// Display all books
void displayAllBooks(const LibraryBook books[], int bookCount) {
    if (bookCount == 0) {
        cout << "\n✗ No books in the library!" << endl;
        return;
    }
    
    cout << "\n--- All Books in Library ---" << endl;
    cout << left << setw(10) << "Book ID" 
         << setw(25) << "Title" 
         << setw(20) << "Author" 
         << setw(20) << "Borrower" 
         << setw(15) << "Borrow Date" << endl;
    cout << string(90, '-') << endl;
    
    for (int i = 0; i < bookCount; i++) {
        books[i].displayBookInfo();
    }
}

// Borrow book menu
void borrowBookMenu(LibraryBook books[], int bookCount) {
    if (bookCount == 0) {
        cout << "\n✗ No books available to borrow!" << endl;
        return;
    }
    
    int id;
    string borrower, borrowDate;
    
    cout << "\n--- Borrow Book ---" << endl;
    cout << "Enter Book ID to borrow: ";
    cin >> id;
    
    int index = -1;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBookID() == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        cout << "✗ Book with ID " << id << " not found!" << endl;
        return;
    }
    
    if (books[index].getBorrowStatus()) {
        cout << "✗ Book is already borrowed by " << books[index].getBorrowerName() << endl;
        return;
    }
    
    cin.ignore();
    cout << "Enter Borrower Name: ";
    getline(cin, borrower);
    
    borrowDate = getCurrentDate();
    books[index].borrowBook(borrower, borrowDate);
}

// Return book menu
void returnBookMenu(LibraryBook books[], int bookCount) {
    if (bookCount == 0) {
        cout << "\n✗ No books in the library!" << endl;
        return;
    }
    
    int id;
    
    cout << "\n--- Return Book ---" << endl;
    cout << "Enter Book ID to return: ";
    cin >> id;
    
    int index = -1;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBookID() == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        cout << "✗ Book with ID " << id << " not found!" << endl;
        return;
    }
    
    if (!books[index].getBorrowStatus()) {
        cout << "✗ Book was not borrowed!" << endl;
        return;
    }
    
    books[index].returnBook();
}

// Search book by ID
void searchBookByID(const LibraryBook books[], int bookCount) {
    if (bookCount == 0) {
        cout << "\n✗ No books in the library!" << endl;
        return;
    }
    
    int id;
    
    cout << "\n--- Search Book by ID ---" << endl;
    cout << "Enter Book ID: ";
    cin >> id;
    
    int index = -1;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBookID() == id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        cout << "✗ Book with ID " << id << " not found!" << endl;
        return;
    }
    
    cout << "\n--- Book Details ---" << endl;
    cout << "Book ID: " << books[index].getBookID() << endl;
    cout << "Title: " << books[index].getTitle() << endl;
    cout << "Author: " << books[index].getAuthor() << endl;
    cout << "Status: " << (books[index].getBorrowStatus() ? "Borrowed" : "Available") << endl;
    if (books[index].getBorrowStatus()) {
        cout << "Borrower: " << books[index].getBorrowerName() << endl;
        cout << "Borrow Date: " << books[index].getBorrowDate() << endl;
    }
}

// Display overdue books
void displayOverdueBooks(const LibraryBook books[], int bookCount, string currentDate) {
    const int ALLOWED_DAYS = 14;
    bool hasOverdue = false;
    
    cout << "\n--- Overdue Books ---" << endl;
    cout << left << setw(10) << "Book ID" 
         << setw(25) << "Title" 
         << setw(20) << "Borrower" 
         << setw(15) << "Borrow Date"
         << setw(15) << "Overdue Days" << endl;
    cout << string(85, '-') << endl;
    
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBorrowStatus()) {
            int overdueDays = books[i].calculateOverdueDays(currentDate, ALLOWED_DAYS);
            if (overdueDays > 0) {
                hasOverdue = true;
                cout << left << setw(10) << books[i].getBookID()
                     << setw(25) << books[i].getTitle()
                     << setw(20) << books[i].getBorrowerName()
                     << setw(15) << books[i].getBorrowDate()
                     << setw(15) << overdueDays << endl;
            }
        }
    }
    
    if (!hasOverdue) {
        cout << "\n✓ No overdue books found!" << endl;
    }
}

// Calculate total fines
void calculateTotalFines(const LibraryBook books[], int bookCount, string currentDate) {
    const int ALLOWED_DAYS = 14;
    double totalFine = 0;
    bool hasOverdue = false;
    
    cout << "\n--- Total Fines Calculation ---" << endl;
    cout << left << setw(10) << "Book ID" 
         << setw(25) << "Title" 
         << setw(20) << "Borrower"
         << setw(15) << "Overdue Days"
         << setw(15) << "Fine (RWF)" << endl;
    cout << string(85, '-') << endl;
    
    for (int i = 0; i < bookCount; i++) {
        if (books[i].getBorrowStatus()) {
            int overdueDays = books[i].calculateOverdueDays(currentDate, ALLOWED_DAYS);
            if (overdueDays > 0) {
                hasOverdue = true;
                double fine = books[i].calculateFine(overdueDays);
                totalFine += fine;
                cout << left << setw(10) << books[i].getBookID()
                     << setw(25) << books[i].getTitle()
                     << setw(20) << books[i].getBorrowerName()
                     << setw(15) << overdueDays
                     << setw(15) << fine << endl;
            }
        }
    }
    
    cout << string(85, '-') << endl;
    cout << "TOTAL FINE AMOUNT: " << totalFine << " RWF" << endl;
    
    if (!hasOverdue) {
        cout << "\n✓ No fines to collect! All books are on time or not borrowed." << endl;
    }
}