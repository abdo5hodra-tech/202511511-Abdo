#ifndef LIBRARYBOOK_H
#define LIBRARYBOOK_H

#include <string>
#include <iostream>
using namespace std;

class LibraryBook {
private:
    int bookID;
    string title;
    string author;
    string borrowerName;
    int daysBorrowed;
    bool isBorrowed;
    string borrowDate; // Format: YYYY-MM-DD

public:
    // Constructors
    LibraryBook();
    LibraryBook(int id, string t, string a);
    
    // Destructor
    ~LibraryBook();
    
    // Getters (Accessors)
    int getBookID() const;
    string getTitle() const;
    string getAuthor() const;
    string getBorrowerName() const;
    int getDaysBorrowed() const;
    bool getBorrowStatus() const;
    string getBorrowDate() const;
    
    // Setters (Mutators)
    void setBookID(int id);
    void setTitle(string t);
    void setAuthor(string a);
    void setBorrowerName(string name);
    void setDaysBorrowed(int days);
    void setBorrowStatus(bool status);
    void setBorrowDate(string date);
    
    // Additional methods
    void borrowBook(string borrower, string date);
    void returnBook();
    int calculateOverdueDays(string currentDate, int allowedDays) const;
    double calculateFine(int overdueDays) const;
    void displayBookInfo() const;
};

#endif