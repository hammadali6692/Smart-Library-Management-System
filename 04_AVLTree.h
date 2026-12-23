#ifndef AVLTREE_H
#define AVLTREE_H
#include "02_Book.h"
#include <algorithm>
class AVLTree {
private:
// define intiakize and set parameters(book, data, lft, rht hght)
    struct Node {
        Book data;
        Node* left;
        Node* right;
        int height;
        Node(Book b) {
            data = b;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };
    Node* root = nullptr;
    // to Get height of a nodes
    int getHeight(Node* node) {
        if (node == nullptr)
            return 0;

        return node->height;
    }
    // Calculateng balance factor
    int getBalance(Node* node) {
        if (node == nullptr)
            return 0;
        return getHeight(node->left) -
               getHeight(node->right);
    }
    // Right rotation
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));
        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));
        return x;
    }
    // Left rotation og tree
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));
        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));
        return y;
    }
   // Insert recursively
    Node* insertNode(Node* node, Book b) {
        if (node == nullptr)
            return new Node(b);
        if (b.id < node->data.id)
            node->left = insertNode(node->left, b);
        else if (b.id > node->data.id)
            node->right = insertNode(node->right, b);
        else
            return node;
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));
        int balance = getBalance(node);
        // Left Left Case
        if (balance > 1 && b.id < node->left->data.id)
            return rotateRight(node);
        // Right Right Case
        if (balance < -1 && b.id > node->right->data.id)
            return rotateLeft(node);
        // Left Right Case
        if (balance > 1 && b.id > node->left->data.id) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // Right Left Case
        if (balance < -1 && b.id < node->right->data.id) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }
    // Find minimum node
    Node* findMin(Node* node) {
        while (node->left != nullptr)
            node = node->left;
        return node;
    }
    // Delete recursively
    Node* deleteNode(Node* node, int id) {
        if (node == nullptr)
            return nullptr;
        if (id < node->data.id)
            node->left = deleteNode(node->left, id);
        else if (id > node->data.id)
            node->right = deleteNode(node->right, id);
        else {
            if (node->left == nullptr ||
                node->right == nullptr) {
                Node* temp = node->left ?
                             node->left : node->right;
                delete node;
                return temp;
            }
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right,
                                     temp->data.id);
        }
        if (node == nullptr)
            return node;
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));
        int balance = getBalance(node);
        // Left Left
        if (balance > 1 &&
            getBalance(node->left) >= 0)
            return rotateRight(node);
        // Left Right
        if (balance > 1 &&
            getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        // Right Right
        if (balance < -1 &&
            getBalance(node->right) <= 0)
            return rotateLeft(node);
        // Right Left
        if (balance < -1 &&
            getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }
    // Search recursively
    Node* searchNode(Node* node, int id) {
        if (node == nullptr || node->data.id == id)
            return node;
        if (id < node->data.id)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }
    // Display in sorted order
    void displayInOrder(Node* node) {
        if (node == nullptr)
            return;
        displayInOrder(node->left);
        cout << "ID: " << node->data.id
             << " | Title: " << node->data.title << endl;
        displayInOrder(node->right);
    }
    // Free memory
    void clear(Node* node) {
        if (node == nullptr)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }
public:
    AVLTree() = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree() {
        clear(root);
    }
    bool insert(Book b) {
        if (searchNode(root, b.id) != nullptr)
            return false;
        root = insertNode(root, b);
        return true;
    }
    bool search(int id, Book &result) {
        Node* found = searchNode(root, id);
        if (found == nullptr)
            return false;
        result = found->data;
        return true;
    }
    bool deleteBook(int id) {
        if (searchNode(root, id) == nullptr)
            return false;
        root = deleteNode(root, id);
        return true;
    }
    void display() {
        displayInOrder(root);
    }
};
#endif