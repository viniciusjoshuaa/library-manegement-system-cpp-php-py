#include "../Book.h"
#include <cassert>
#include <iostream>

using namespace std;

void testBorrowBookDecreasesStock() {
    Book book;

    bool created = book.setBookDetails(
        "Clean Code",
        "Robert C. Martin",
        "20003",
        "03/03/2022",
        4
    );

    assert(created == true);
    assert(book.getStock() == 4);

    bool borrowed = book.borrowBook();

    assert(borrowed == true);
    assert(book.getStock() == 3);
}

void testCannotBorrowWhenStockIsZero() {
    Book book;

    bool created = book.setBookDetails(
        "Design Patterns",
        "Erich Gamma",
        "20004",
        "04/04/2023",
        0
    );

    assert(created == true);
    assert(book.getStock() == 0);

    bool borrowed = book.borrowBook();

    assert(borrowed == false);
    assert(book.getStock() == 0);
}

void testReturnBookIncreasesStock() {
    Book book;

    book.setBookDetails(
        "The Hobbit",
        "J.R.R. Tolkien",
        "20001",
        "01/01/2020",
        2
    );

    bool returned = book.returnBook();

    assert(returned == true);
    assert(book.getStock() == 3);
}

int main() {
    testBorrowBookDecreasesStock();
    testCannotBorrowWhenStockIsZero();
    testReturnBookIncreasesStock();

    cout << "All C++ tests passed.\n";

    return 0;
}