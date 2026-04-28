#pragma once
#include <string>

class Book {
private:
    std::string Title, Author, ISBN, DateAdd;
    int Stock;

public:
    Book();
    Book(std::string title, std::string author, std::string isbn, std::string date);
    Book(std::string title, std::string author, std::string isbn, std::string date, int stock);

    bool isValidISBN(const std::string& isbn);
    bool isValidDate(const std::string& date);

    bool setBookDetails(std::string title, std::string author, std::string isbn, std::string date);
    bool setBookDetails(std::string title, std::string author, std::string isbn, std::string date, int stock);

    void displayBookDetails() const;
    bool isAvailable() const;

    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getISBN() const;
    std::string getDateAdd() const;
    int getStock() const;

    bool borrowBook();
    bool returnBook();

    static bool compareISBN(const Book& a, const Book& b);

    static void sortBookData(Book books[], int size);
    static void sortAscending(Book books[], int size);
    static void sortDescending(Book books[], int size);
    static void sortMixed(Book books[], int size);
};