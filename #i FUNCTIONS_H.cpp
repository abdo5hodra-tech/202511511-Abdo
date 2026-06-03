#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "LibraryBook.h"

// Global constants
const int MAX_BOOKS = 100;

// Function declarations
void addBook(LibraryBook books[], int &bookCount);
void displayAllBooks(const LibraryBook books[], int bookCount);
void borrowBookMenu(LibraryBook books[], int bookCount);
void returnBookMenu(LibraryBook books[], int bookCount);
void searchBookByID(const LibraryBook books[], int bookCount);
void displayOverdueBooks(const LibraryBook books[], int bookCount, string currentDate);
void calculateTotalFines(const LibraryBook books[], int bookCount, string currentDate);
string getCurrentDate();

#endif