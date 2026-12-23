#include <iostream>
#include <string>
#include <limits>
#include "02_Book.h"
#include "03_UnsortedArray.h"
#include "04_AVLTree.h"
#include "05_HashTable.h"
using namespace std;
int main() {
    UnsortedArray array;
    AVLTree avl;
    HashTable hash;
    int choice;
    do {
        cout << "\n===== SMART LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book\n";
        cout << "3. Delete Book\n";
        cout << "4. Display All Books\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        // Validate menu input
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }
        if (choice == 1) {
            Book b;
            cout << "Enter Book ID: ";
            if (!(cin >> b.id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Book ID! Please enter a number.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter Book Title: ";
            getline(cin, b.title);
            if (b.title.empty()) {
                cout << "Book title cannot be empty!\n";
                continue;
            }
            cout << "\nInsertion Results:\n";
            cout << "Unsorted Array: "
                 << (array.insert(b) ? "Added" : "Already Exists / Capacity Full") << endl;
            cout << "AVL Tree: "
                 << (avl.insert(b) ? "Added" : "Already Exists") << endl;
            cout << "Hash Table: "
                 << (hash.insert(b) ? "Added" : "Already Exists / Table Full") << endl;
        }
        else if (choice == 2) {
            int id;
            Book result;
            cout << "Enter Book ID to search: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Book ID!\n";
                continue;
            }
            cout << "\nSearch Results:\n";
            if (array.search(id, result))
                cout << "Unsorted Array: Found - " << result.title << endl;
            else
                cout << "Unsorted Array: Not Found\n";
            if (avl.search(id, result))
                cout << "AVL Tree: Found - " << result.title << endl;
            else
                cout << "AVL Tree: Not Found\n";
            if (hash.search(id, result))
                cout << "Hash Table: Found - " << result.title << endl;
            else
                cout << "Hash Table: Not Found\n";
        }
        else if (choice == 3) {
            int id;
            cout << "Enter Book ID to delete: ";
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid Book ID!\n";
                continue;
            }
            cout << "\nDeletion Results:\n";
            cout << "Unsorted Array: "
                 << (array.deleteBook(id) ? "Deleted" : "Not Found") << endl;
            cout << "AVL Tree: "
                 << (avl.deleteBook(id) ? "Deleted" : "Not Found") << endl;
            cout << "Hash Table: "
                 << (hash.deleteBook(id) ? "Deleted" : "Not Found") << endl;
        }
        else if (choice == 4) {
            cout << "\n--- UNSORTED ARRAY ---\n";
            array.display();
            cout << "\n--- AVL TREE ---\n";
            avl.display();
            cout << "\n--- HASH TABLE ---\n";
            hash.display();
        }
        else if (choice == 5) {
            cout << "Program ended.\n";
        }
        else {
            cout << "Invalid choice! Please select 1-5.\n";
        }
    } while (choice != 5);
    return 0;
}