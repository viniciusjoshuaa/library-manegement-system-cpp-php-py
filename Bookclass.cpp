#include "Book.h"
#include <iostream>
#include <cctype>
#include <regex>
#include <algorithm>

using namespace std;

Book::Book() {
    Title = Author = ISBN = DateAdd = "";
    Stock = 0;
}

Book::Book(string title, string author, string isbn, string date) {
    setBookDetails(title, author, isbn, date, 1);
}

Book::Book(string title, string author, string isbn, string date, int stock) {
    setBookDetails(title, author, isbn, date, stock);
}

bool Book::isValidISBN(const string& isbn) {
    return !isbn.empty() && all_of(isbn.begin(), isbn.end(), ::isdigit);
}

bool Book::isValidDate(const string& date) {
    regex pattern("^(0[1-9]|[12][0-9]|3[01])/(0[1-9]|1[0-2])/\\d{4}$");
    return regex_match(date, pattern);
}

bool Book::setBookDetails(string title, string author, string isbn, string date) {
    return setBookDetails(title, author, isbn, date, 1);
}

bool Book::setBookDetails(string title, string author, string isbn, string date, int stock) {
    if (title.empty() || author.empty()) {
        cout << "Invalid data. Title and author cannot be empty." << endl;
        return false;
    }

    if (!isValidISBN(isbn)) {
        cout << "Invalid ISBN. It must be numeric." << endl;
        return false;
    }

    if (!isValidDate(date)) {
        cout << "Invalid date. Use dd/mm/yyyy format." << endl;
        return false;
    }

    if (stock < 0) {
        cout << "Invalid stock. Stock cannot be negative." << endl;
        return false;
    }

    Title = title;
    Author = author;
    ISBN = isbn;
    DateAdd = date;
    Stock = stock;

    return true;
}

void Book::displayBookDetails() const {
    cout << "\nBook Details:\n"
        << "Title: " << Title << endl
        << "Author: " << Author << endl
        << "ISBN: " << ISBN << endl
        << "Date Added: " << DateAdd << endl
        << "Stock: " << Stock << endl
        << "Availability: " << (isAvailable() ? "Available" : "Unavailable") << "\n";
}

bool Book::isAvailable() const {
    return Stock > 0;
}

string Book::getTitle() const { return Title; }
string Book::getAuthor() const { return Author; }
string Book::getISBN() const { return ISBN; }
string Book::getDateAdd() const { return DateAdd; }
int Book::getStock() const { return Stock; }

bool Book::borrowBook() {
    if (Stock > 0) {
        Stock--;
        cout << "Book borrowed successfully!\n";
        return true;
    }

    cout << "Error: Book is unavailable. No stock left.\n";
    return false;
}

bool Book::returnBook() {
    Stock++;
    cout << "Book returned successfully!\n";
    return true;
}

bool Book::compareISBN(const Book& a, const Book& b) {
    return a.getISBN() < b.getISBN();
}

void Book::sortBookData(Book books[], int size) {
    sort(books, books + size, compareISBN);
}

void Book::sortAscending(Book books[], int size) {
    sort(books, books + size, [](const Book& a, const Book& b) {
        return a.getTitle() < b.getTitle();
    });
}

void Book::sortDescending(Book books[], int size) {
    sort(books, books + size, [](const Book& a, const Book& b) {
        return a.getTitle() > b.getTitle();
    });
}

void Book::sortMixed(Book books[], int size) {
    sort(books, books + size, [](const Book& a, const Book& b) {
        if (a.getTitle() == b.getTitle()) {
            return a.getISBN() < b.getISBN();
        }

        return a.getTitle() < b.getTitle();
    });
}