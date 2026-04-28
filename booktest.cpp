#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "Book.h"

using namespace std;

const string CSV_FILE = "data/books_import.csv";

void displayMenu() {
    cout << "\n==================================\n";
    cout << " Community Library Management System\n";
    cout << "==================================\n";
    cout << " 1 : Add Book Manually\n";
    cout << " 2 : Display Books\n";
    cout << " 3 : Borrow Book\n";
    cout << " 4 : Return Book\n";
    cout << " 5 : Delete Book\n";
    cout << " 6 : Sort Ascending\n";
    cout << " 7 : Sort Descending\n";
    cout << " 8 : Sort Mixed\n";
    cout << " 9 : Save Books to CSV\n";
    cout << "10 : Exit\n";
    cout << " Select an option: ";
}

vector<Book> loadBooksFromCSV(const string& filePath) {
    vector<Book> books;
    ifstream file(filePath);

    if (!file.is_open()) {
        cout << "CSV file not found. You can add books manually or run the Python script first.\n";
        return books;
    }

    string line;
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);

        string title, author, isbn, date, stockText;

        getline(ss, title, ';');
        getline(ss, author, ';');
        getline(ss, isbn, ';');
        getline(ss, date, ';');
        getline(ss, stockText, ';');

        int stock = 0;

        try {
            stock = stoi(stockText);
        }
        catch (...) {
            stock = 0;
        }

        Book book;

        if (book.setBookDetails(title, author, isbn, date, stock)) {
            books.push_back(book);
        }
    }

    file.close();
    return books;
}

void saveBooksToCSV(const string& filePath, const vector<Book>& books) {
    ofstream file(filePath);

    if (!file.is_open()) {
        cout << "Error: Could not save CSV file.\n";
        return;
    }

    file << "titulo;autor;isbn;data_adicao;estoque\n";

    for (const Book& book : books) {
        file << book.getTitle() << ";"
            << book.getAuthor() << ";"
            << book.getISBN() << ";"
            << book.getDateAdd() << ";"
            << book.getStock() << "\n";
    }

    file.close();
    cout << "Books saved successfully to CSV.\n";
}

Book* findBookByISBN(vector<Book>& books, const string& isbn) {
    for (Book& book : books) {
        if (book.getISBN() == isbn) {
            return &book;
        }
    }

    return nullptr;
}

int main() {
    vector<Book> books = loadBooksFromCSV(CSV_FILE);

    bool result;
    string title, author, isbn, date;
    int stock;
    int choice;
    string isbnToFind;

    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "Enter Book Title: ";
            getline(cin, title);

            cout << "Enter Book Author: ";
            getline(cin, author);

            cout << "Enter Book ISBN: ";
            getline(cin, isbn);

            cout << "Enter Book Date (dd/mm/yyyy): ";
            getline(cin, date);

            cout << "Enter Stock: ";
            cin >> stock;
            cin.ignore();

            Book newBook;
            result = newBook.setBookDetails(title, author, isbn, date, stock);

            if (result) {
                books.push_back(newBook);
                cout << "Book added successfully.\n";
            }
            else {
                cout << "Failed to add book. Invalid details.\n";
            }

            break;
        }

        case 2: {
            cout << "\nList of Books:\n";

            if (books.empty()) {
                cout << "No books registered.\n";
            }

            for (const Book& book : books) {
                book.displayBookDetails();
            }

            break;
        }

        case 3: {
            cout << "Enter ISBN of book to borrow: ";
            getline(cin, isbnToFind);

            Book* book = findBookByISBN(books, isbnToFind);

            if (book == nullptr) {
                cout << "Book not found.\n";
            }
            else {
                book->borrowBook();
                saveBooksToCSV(CSV_FILE, books);
            }

            break;
        }

        case 4: {
            cout << "Enter ISBN of book to return: ";
            getline(cin, isbnToFind);

            Book* book = findBookByISBN(books, isbnToFind);

            if (book == nullptr) {
                cout << "Book not found.\n";
            }
            else {
                book->returnBook();
                saveBooksToCSV(CSV_FILE, books);
            }

            break;
        }

        case 5: {
            cout << "Enter ISBN of book to delete: ";
            getline(cin, isbnToFind);

            auto it = books.begin();
            bool found = false;

            while (it != books.end()) {
                if (it->getISBN() == isbnToFind) {
                    books.erase(it);
                    cout << "Book deleted successfully.\n";
                    found = true;
                    saveBooksToCSV(CSV_FILE, books);
                    break;
                }

                ++it;
            }

            if (!found) {
                cout << "Book not found.\n";
            }

            break;
        }

        case 6: {
            if (!books.empty()) {
                Book::sortAscending(books.data(), books.size());
            }

            cout << "Books sorted in ascending order by title.\n";
            break;
        }

        case 7: {
            if (!books.empty()) {
                Book::sortDescending(books.data(), books.size());
            }

            cout << "Books sorted in descending order by title.\n";
            break;
        }

        case 8: {
            if (!books.empty()) {
                Book::sortMixed(books.data(), books.size());
            }

            cout << "Books sorted in mixed order by title and ISBN.\n";
            break;
        }

        case 9: {
            saveBooksToCSV(CSV_FILE, books);
            break;
        }

        case 10: {
            saveBooksToCSV(CSV_FILE, books);
            cout << "Exiting program.\n";
            return 0;
        }

        default:
            cout << "Invalid option. Please try again.\n";
        }
    }
}