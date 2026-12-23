#ifndef HASHTABLE_H
#define HASHTABLE_H
#include "02_Book.h"
class HashTable {
private:
    static const int SIZE = 20011;
    struct Entry {
        Book data;
        bool occupied;
        bool deleted;
        Entry() {
            occupied = false;
            deleted = false;
        }
    };
    Entry table[SIZE];
    // Hash function
    int hashFunction(int id) {
        return (id % SIZE + SIZE) % SIZE;
    }
public:
    HashTable() = default;
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    // Insert a book
    bool insert(Book b) {
        int index = hashFunction(b.id);
        int firstDeleted = -1;
        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;

            if (table[pos].occupied) {
                if (table[pos].data.id == b.id)
                    return false;
            }
            else {
                if (table[pos].deleted) {
                    if (firstDeleted == -1)
                        firstDeleted = pos;
                }
                else {
                    if (firstDeleted != -1)
                        pos = firstDeleted;
                    table[pos].data = b;
                    table[pos].occupied = true;
                    table[pos].deleted = false;
                    return true;
                }
            }
        }
        if (firstDeleted != -1) {
            table[firstDeleted].data = b;
            table[firstDeleted].occupied = true;
            table[firstDeleted].deleted = false;
            return true;
        }
        return false;
    }
    // Search a book
    bool search(int id, Book &result) {
        int index = hashFunction(id);
        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;
            if (!table[pos].occupied &&
                !table[pos].deleted)
                return false;
            if (table[pos].occupied &&
                table[pos].data.id == id) {
                result = table[pos].data;
                return true;
            }
        }
        return false;
    }
    // Delete a book
    bool deleteBook(int id) {
        int index = hashFunction(id);
        for (int i = 0; i < SIZE; i++) {
            int pos = (index + i) % SIZE;
            if (!table[pos].occupied &&
                !table[pos].deleted)
                return false;
            if (table[pos].occupied &&
                table[pos].data.id == id) {
                table[pos].occupied = false;
                table[pos].deleted = true;
                return true;
            }
        }
        return false;
    }
    // Display all books
    void display() {
        for (int i = 0; i < SIZE; i++) {
            if (table[i].occupied) {
                cout << "ID: " << table[i].data.id
                     << " | Title: "
                     << table[i].data.title << endl;
            }
        }
    }
};
#endif