
# Smart Library Management System

A C++ based semester project developed for the **Data Structures and Algorithms (DSA)** course. The project implements and compares three different data structures for managing library book records.

## Project Purpose
The purpose of this project is to understand the practical implementation of data structures in C++ and compare their performance through benchmarking.

## Data Structures Used
- **Unsorted Array** – Stores and manages book records.
- **AVL Tree** – Maintains balanced data for efficient operations.
- **Hash Table** – Uses hashing and linear probing for book management.

## Features
- Add new books.
- Search books by ID.
- Delete book records.
- Display all books.
- Handle duplicate book IDs.
- Compare data structure performance through benchmarking.

## Performance Benchmarking
The project compares the execution time of:
- Insertion
- Successful Search
- Unsuccessful Search
- Ordered Retrieval
- Deletion

Tests are performed using different dataset sizes and insertion orders. Results are saved in CSV files for analysis.

## Technologies Used
- C++
- C++ Standard Library
- Data Structures and Algorithms
- CSV for benchmark results

## Project Files
- `01_main.cpp` – Main program and menu.
- `02_Book.h` – Book structure.
- `03_UnsortedArray.h` – Unsorted Array implementation.
- `04_AVLTree.h` – AVL Tree implementation.
- `05_HashTable.h` – Hash Table implementation.
- `06_benchmark.cpp` – Benchmark testing.
- `benchmark_results.csv` – Benchmark results.
- `benchmark_results_updated.csv` – Updated benchmark results.

## How to Compile and Run

Compile the main program:
```bash
g++ -std=c++17 01_main.cpp -o library
```

Run:
```bash
./library
```

Compile the benchmark:
```bash
g++ -std=c++17 06_benchmark.cpp -o benchmark
```

## Project Type
Semester Project – Data Structures and Algorithms (DSA)
