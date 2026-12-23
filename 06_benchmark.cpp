#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <fstream>
#include <string>
#include <stdexcept>
#include "02_Book.h"
#include "03_UnsortedArray.h"
#include "04_AVLTree.h"
#include "05_HashTable.h"
using namespace std;
using namespace chrono;
const int RUNS = 5;
// Calculate median of 5 measurements
double getMedian(vector<double> times) {
    sort(times.begin(), times.end());
    return times[times.size() / 2];
}
// Generate books with unique IDs
vector<Book> generateBooks(int n) {
    vector<Book> books;
    for (int i = 1; i <= n; i++) {
        Book b;
        b.id = i;
        b.title = "Book_" + to_string(i);
        books.push_back(b);
    }
    return books;
}
// Measure insertion time
template <typename DS>
double testInsertion(const vector<Book>& books) {
    DS ds;
    auto start = high_resolution_clock::now();
    for (const Book& b : books) {
        if (!ds.insert(b))
            throw runtime_error("Insertion failed!");
    }
    auto end = high_resolution_clock::now();
    return duration<double, milli>(end - start).count();
}
// Measure successful search time
template <typename DS>
double testSearch(const vector<Book>& books) {
    DS ds;
    for (const Book& b : books)
        ds.insert(b);
    Book result;
    int checksum = 0;
    auto start = high_resolution_clock::now();
    for (const Book& b : books) {
        if (ds.search(b.id, result))
            checksum += result.id;
    }
    auto end = high_resolution_clock::now();
    if (checksum == -1)
        cout << checksum;
    return duration<double, milli>(end - start).count();
}
// Measure deletion time
template <typename DS>
double testDeletion(const vector<Book>& books) {
    DS ds;
    for (const Book& b : books)
        ds.insert(b);

    auto start = high_resolution_clock::now();
    for (const Book& b : books) {
        if (!ds.deleteBook(b.id))
            throw runtime_error("Deletion failed!");
    }
    auto end = high_resolution_clock::now();
    return duration<double, milli>(end - start).count();
}
// Run one benchmark and save median result
template <typename DS>
void runBenchmark(
    const vector<Book>& books,
    const string& structure,
    const string& order,
    ofstream& file
) {
    vector<double> insertTimes;
    vector<double> searchTimes;
    vector<double> deleteTimes;
    for (int i = 0; i < RUNS; i++) {
        insertTimes.push_back(testInsertion<DS>(books));
        searchTimes.push_back(testSearch<DS>(books));
        deleteTimes.push_back(testDeletion<DS>(books));
    }
    double insertMedian = getMedian(insertTimes);
    double searchMedian = getMedian(searchTimes);
    double deleteMedian = getMedian(deleteTimes);
    file << structure << ","
         << books.size() << ","
         << order << ","
         << insertMedian << ","
         << searchMedian << ","
         << deleteMedian << "\n";
    cout << structure << " | "
         << books.size() << " books | "
         << order << " insertion | "
         << "Insert: " << insertMedian << " ms | "
         << "Search: " << searchMedian << " ms | "
         << "Delete: " << deleteMedian << " ms\n";
}
int main() {
    ofstream file("benchmark_results.csv");
    if (!file.is_open()) {
        cout << "Could not create results file!\n";
        return 1;
    }
    file << "Structure,Books,Insertion_Order,"
         << "Insertion_ms,Search_ms,Deletion_ms\n";

    vector<int> sizes = {100, 1000, 10000};
    cout << "\n===== SMART LIBRARY BENCHMARK =====\n";
    cout << "Each test runs 5 times.\n\n";
    try {
        for (int n : sizes) {
            vector<Book> books = generateBooks(n);
            vector<Book> sortedBooks = books;
            vector<Book> randomBooks = books;
            random_device rd;
            mt19937 generator(rd());
            shuffle(
                randomBooks.begin(),
                randomBooks.end(),
                generator
            );
            cout << "\n===== DATA SIZE: " << n << " =====\n";
            // Random insertion
            runBenchmark<UnsortedArray>(
                randomBooks, "Unsorted Array", "Random", file
            );
            runBenchmark<AVLTree>(
                randomBooks, "AVL Tree", "Random", file
            );
            runBenchmark<HashTable>(
                randomBooks, "Hash Table", "Random", file
            );
            // Sorted insertion
            runBenchmark<UnsortedArray>(
                sortedBooks, "Unsorted Array", "Sorted", file
            );
            runBenchmark<AVLTree>(
                sortedBooks, "AVL Tree", "Sorted", file
            );
            runBenchmark<HashTable>(
                sortedBooks, "Hash Table", "Sorted", file
            );
        }
    }
    catch (const exception& e) {
        cout << "\nBenchmark error: " << e.what() << endl;
        file.close();
        return 1;
    }
    file.close();
    cout << "\n====================================\n";
    cout << "Benchmark completed successfully!\n";
    cout << "Results saved in benchmark_results.csv\n";
    return 0;
}

// g++ -std=c++17 -O2 06_benchmark.cpp -o benchmark.exe