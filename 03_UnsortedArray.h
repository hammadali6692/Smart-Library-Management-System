#ifndef UNSORTEDARRAY_H
#define UNSORTEDARRAY_H
#include "02_Book.h"
#include <vector>
#include <iostream>
using namespace std;
class UnsortedArray {
private:
    vector<Book> books;
public:
    // Inerting a new books i
    bool insert(Book b) {
        if (books.size() >= 100000)
            return false;
        Book result;
        if (search(b.id, result))
            return false;
        books.push_back(b);
        return true;
    }
    // search books by their ID nums
    bool search(int id, Book &result) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].id == id) {
                result = books[i];
                return true;
            }
        }
        return false;
    }
    // Delete book by ID refrnce
    bool deleteBook(int id) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].id == id) {
                books.erase(books.begin() + i);
                return true;
            }
        }
        return false;
    }
    // Diplay all books 
    void display() {
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (size_t i = 0; i < books.size(); i++) {

            cout << "ID: " << books[i].id
                 << " | Title: " << books[i].title << endl;
        }
    }
};
#endif