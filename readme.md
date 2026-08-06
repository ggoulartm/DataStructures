# C++ Data Structures & Performance Analysis

This repository provides modern C++ implementations of fundamental data structures and algorithms. The primary focus is on the practical performance analysis of these structures, offering a benchmarking framework to compare their operational complexities with increasing data volume.

## Features

*   **Generic Implementations**: Data structures are implemented using C++ templates for broad applicability with various data types.
*   **Performance Benchmarking**: A built-in benchmarking suite (`main.cpp`) measures the performance of insertion and search operations across different data structures.
*   **Data Visualization**: The project leverages `gnuplot` to automatically generate plots from benchmark data, providing a clear visual comparison of algorithmic complexity.
*   **Educational Focus**: The code is well-commented and structured to serve as a learning resource for understanding the trade-offs between different data structures.

## Implemented Data Structures

The following data structures have been implemented. Most implementations support common methods for access, search, insertion, and deletion.

*   **`Array`**: A dynamic array that automatically grows and shrinks.
*   **`LinkedList`**: A singly linked list.
*   **`DoublyLinkedList`**: A doubly linked list (used in benchmarks).
*   **`Stack`**: A Last-In, First-Out (LIFO) container built upon `LinkedList`.
*   **`Queue`**: A First-In, First-Out (FIFO) container built upon `LinkedList`.
*   **`HashTable`**: A hash table using separate chaining with `LinkedList` to resolve collisions.
*   **`BinarySearchTree`**: A classic binary search tree with support for traversal, search, insertion, and removal.

## How to Run the Benchmark

The `main.cpp` file contains the benchmarking logic. To run the performance tests, you will need a C++ compiler (supporting C++11 or later) and `gnuplot` installed and available in your system's PATH.

1.  **Compile the project**:
    ```bash
    g++ -std=c++11 -o benchmark main.cpp
    ```

2.  **Run the executable**:
    ```bash
    ./benchmark
    ```

The program will execute a series of tests, printing the time taken for insertion and search operations to the console for various data sizes. It will generate `.dat` files for each data structure and then launch `gnuplot` to display the performance graphs.

## Future Work

This project is continuously evolving. The future roadmap includes:

### Advanced Data Structures
*   Add a `Graph` data structure.
*   Optimise data structures' implementation.
*   Compare benchmark with [Big-O Cheat Sheet](https://www.bigocheatsheet.com/).

### Algorithms

The following algorithms are targeted for future implementation, leveraging the data structures in this repository.

*   **Sorting Algorithms**:
    *   Blubblesort, Selection Sort, Insertion Sort
    *   Quicksort, Mergesort, Heapsort
    *   Timsort, Tree Sort, Shell Sort
    *   Bucket Sort, Radix Sort, Counting Sort

*   **Pathfinding Algorithms**:
    *   Dijkstra's Algorithm
    *   Bellman-Ford Algorithm
    *   A* Search Algorithm
    *   Depth-First Search
    *   Breadth-First Search
