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
*   **`Graph`**: A weighted adjacency-list graph (directed or undirected).

## Algorithms

*   **Sorting** (`Algorithms/sorting.hpp`, namespace `sorting`): bubble, selection, insertion, quick, merge, heap, Tim, tree, shell, bucket, radix and counting sort.
*   **Pathfinding** (`Algorithms/pathfinding.hpp`, namespace `pathfinding`): Dijkstra, Bellman-Ford, A\*, depth-first search and breadth-first search.

Counting sort rejects negative values and `INT_MAX`. A* normalizes the goal heuristic to zero; its other heuristic estimates must be admissible for an optimal path. Bellman-Ford requires finite reachable edge weights and throws on arithmetic overflow or unrepresentable finite distances. When it reports a reachable negative cycle, distances are provisional and `pathTo` rejects reachable targets.

Run the test suite (`tests/`) with:

```bash
make test        # plain build
make test-asan   # with AddressSanitizer + UBSan
```

The suite includes edge cases for empty containers, tail-pointer mutations, hash-table rehashing, sorted and adversarial sorting inputs, graph cycles, negative weights and 200,000-vertex traversals.

## How to Run the Benchmark

The `main.cpp` file contains the benchmarking logic. To run the performance tests, you need a C++ compiler supporting C++11 or later. Install `gnuplot` and add it to `PATH` if you also want graphs.

1. **Compile and run**:
    ```bash
    make benchmark
    ./benchmark
    ```

You can also compile directly:

```bash
g++ -std=c++11 -O2 -o benchmark main.cpp
./benchmark
```

The benchmark writes one `.dat` file per structure and prints insert/search timings for n = 5 through 1000. It skips plotting with a message when `gnuplot` is unavailable.

Clean generated binaries with:

```bash
make clean
```

## Future Work

*   Add a balanced tree or a complete AVL implementation.
*   Extend the benchmark to larger sizes and repeated median runs.
*   Compare additional measurements against [Big-O Cheat Sheet](https://www.bigocheatsheet.com/) data.
