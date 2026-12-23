#include "common.hpp"

#include <chrono>
#include <fstream>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

// Benchmark for structures that insert at a specific index (Array, LinkedList)
template<typename IndexedContainer>
void benchmarkIndexed(const std::string& name, const std::vector<int>& sizes) {
    using clock = std::chrono::high_resolution_clock;

    std::ofstream dataFile(name + ".dat");
    dataFile << "n duration_insert duration_search" << std::endl;

    std::cout << "=== " << name << " ===" << std::endl;

    for (int n : sizes) {
        auto start = clock::now();
        IndexedContainer container;

        for (int i = 0; i < n; ++i) {
            container.insert(i, 0); // Always insert at the beginning
        }

        auto end = clock::now();
        auto duration_insert = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        volatile intptr_t dummy = 0; // Use volatile to prevent optimization
        start = clock::now();
        for (int i = 0; i < n; ++i) {
            // Accumulate pointer results to ensure search is not optimized away
            dummy += reinterpret_cast<intptr_t>(container.search(i));
        }
        end = clock::now();
        auto duration_search =
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        if (dummy == -1) {
             // This block will likely never be entered, but it forces the compiler
             // to treat 'dummy' as a value that is read, preventing its calculation
             // from being optimized away.
             std::cout << "dummy" << std::endl;
        }

        dataFile << n << " " << duration_insert << " " << duration_search << std::endl;
        std::cout << "n=" << n
                  << " insert=" << duration_insert << "us"
                  << " search=" << duration_search << "us" << std::endl;
    }

    dataFile.close();
}

// Benchmark for structures that add without an index (Stack, Queue)
template<typename SequentialContainer>
void benchmarkSequential(const std::string& name, const std::vector<int>& sizes) {
    using clock = std::chrono::high_resolution_clock;

    std::ofstream dataFile(name + ".dat");
    dataFile << "n duration_insert duration_search" << std::endl;

    std::cout << "=== " << name << " ===" << std::endl;

    for (int n : sizes) {
        auto start = clock::now();
        SequentialContainer container;

        for (int i = 0; i < n; ++i) {
            container.insert(i); // Assumes insert calls push/enqueue
        }

        auto end = clock::now();
        auto duration_insert = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        volatile intptr_t dummy = 0; // Use volatile to prevent optimization
        start = clock::now();
        for (int i = 0; i < n; ++i) {
            // Accumulate pointer results to ensure search is not optimized away
            dummy += reinterpret_cast<intptr_t>(container.search(i));
        }
        end = clock::now();
        auto duration_search =
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        if (dummy == -1) {
             // This block will likely never be entered, but it forces the compiler
             // to treat 'dummy' as a value that is read, preventing its calculation
             // from being optimized away.
             std::cout << "dummy" << std::endl;
        }

        dataFile << n << " " << duration_insert << " " << duration_search << std::endl;
        std::cout << "n=" << n
                  << " insert=" << duration_insert << "us"
                  << " search=" << duration_search << "us" << std::endl;
    }

    dataFile.close();
}

// Specific benchmark for HashTable
void benchmarkHashTable(const std::string& name, const std::vector<int>& sizes) {
    using clock = std::chrono::high_resolution_clock;

    std::ofstream dataFile(name + ".dat");
    dataFile << "n duration_insert duration_search" << std::endl;

    std::cout << "=== " << name << " ===" << std::endl;

    for (int n : sizes) {
        auto start = clock::now();
        HashTable<int, int> container;

        for (int i = 0; i < n; ++i) {
            container.insert(i, 0); // Insert with a key and value
        }

        auto end = clock::now();
        auto duration_insert = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

        volatile intptr_t dummy = 0; // Use volatile to prevent optimization
        start = clock::now();
        for (int i = 0; i < n; ++i) {
            int randomNumber = rand() % n; // Generate a random number within the range of inserted keys 
            // Accumulate pointer results to ensure search is not optimized away
            dummy += reinterpret_cast<intptr_t>(container.search(randomNumber));
        }

        end = clock::now();
        auto duration_search =
            std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        
        if (dummy == -1) {
             // This block will likely never be entered, but it forces the compiler
             // to treat 'dummy' as a value that is read, preventing its calculation
             // from being optimized away.
             std::cout << "dummy" << std::endl;
        }

        dataFile << n << " " << duration_insert << " " << duration_search << std::endl;
        std::cout << "n=" << n << " insert=" << duration_insert << "us" << " search=" << duration_search << "us" << std::endl;
    }

    dataFile.close();
}

int main() {
    std::vector<int> sizes = {5, 10, 20, 50, 100, 150, 200, 300, 500, 800, 1000};

    benchmarkIndexed<Array<int, 1024>>("Array", sizes); // Changed capacity to 1024 for larger N
    benchmarkIndexed<LinkedList<int>>("LinkedList", sizes);
    benchmarkIndexed<DoublyLinkedList<int>>("DoublyLinkedList", sizes);
    benchmarkSequential<Queue<int>>("Queue", sizes);
    benchmarkSequential<Stack<int>>("Stack", sizes);
    benchmarkHashTable("HashTable", sizes);
    benchmarkSequential<BinarySearchTree>("BinarySearchTree", sizes);


    // Gnuplot commands (unchanged from your original)
    if (system("gnuplot --version > /dev/null 2>&1") != 0) {
        std::cout << "gnuplot not found; skipping plots (.dat files were written)." << std::endl;
        return 0;
    }

    system("gnuplot -p -e \""
           "set title 'Performance Comparison: Insert vs Search';"
           "set xlabel 'Number of Elements (n)';"
           "set ylabel 'Time (µs)';"
           "set grid;"
           "set autoscale;"
           "set key top left;"
           "plot 'Array.dat' u 1:2 with linespoints lc 'red' pt 7 ps 0.5 title 'Array Insert', "
           "'Array.dat' u 1:3 with linespoints lc 'red' dt 2 pt 6 ps 0.5 title 'Array Search', "
           "'LinkedList.dat' u 1:2 with linespoints lc 'blue' pt 7 ps 0.5 title 'LinkedList Insert', "
           "'LinkedList.dat' u 1:3 with linespoints lc 'blue' dt 2 pt 6 ps 0.5 title 'LinkedList Search', "
           "'DoublyLinkedList.dat' u 1:2 with linespoints lc 'black' pt 7 ps 0.5 title 'DoublyLinkedList Insert', "
           "'DoublyLinkedList.dat' u 1:3 with linespoints lc 'black' dt 2 pt 6 ps 0.5 title 'DoublyLinkedList Search', "
           "'Queue.dat' u 1:2 with linespoints lc 'green' pt 7 ps 0.5 title 'Queue Insert', "
           "'Queue.dat' u 1:3 with linespoints lc 'green' dt 2 pt 6 ps 0.5 title 'Queue Search', "
           "'Stack.dat' u 1:2 with linespoints lc 'purple' pt 7 ps 0.5 title 'Stack Insert', "
           "'Stack.dat' u 1:3 with linespoints lc 'purple' dt 2 pt 6 ps 0.5 title 'Stack Search', "
           "'HashTable.dat' u 1:2 with linespoints lc 'orange' pt 7 ps 0.5 title 'HashTable Insert', "
           "'HashTable.dat' u 1:3 with linespoints lc 'orange' dt 2 pt 6 ps 0.5 title 'HashTable Search', "
           "'BinarySearchTree.dat' u 1:2 with linespoints lc 'gray' pt 7 ps 0.5 title 'BinarySearchTree Insert', "
           "'BinarySearchTree.dat' u 1:3 with linespoints lc 'gray' dt 2 pt 6 ps 0.5 title 'BinarySearchTree Search';"
           "pause -1 'Press Enter to continue...';"
           "set title 'Insert Performance with Fits';"
           "f_arr(x) = a1*x**2 + b1*x + c1;"
           "fit f_arr(x) 'Array.dat' u 1:2 via a1,b1,c1;"
           "f_ll(x) = a2*x**2 + b2*x + c2;"
           "fit f_ll(x) 'LinkedList.dat' u 1:2 via a2,b2,c2;"
           "f_dll(x) = a6*x**2 + b6*x + c6;"
           "fit f_dll(x) 'DoublyLinkedList.dat' u 1:2 via a6,b6,c6;"
           "f_q(x) = a3*x**2 + b3*x + c3;"
           "fit f_q(x) 'Queue.dat' u 1:2 via a3,b3,c3;"
           "f_s(x) = a4*x + c4;"
           "fit f_s(x) 'Stack.dat' u 1:2 via a4,c4;"
           "f_ht(x) = a5*x*log(x) + c5;"
           "fit f_ht(x) 'HashTable.dat' u 1:2 via a5,c5;"
           "f_bst(x) = a7*x**2 + b7;"
           "fit f_bst(x) 'BinarySearchTree.dat' u 1:2 via a7,b7;"
           "plot 'Array.dat' u 1:2 with points pt 7 lc 'red' title 'Array Insert', f_arr(x) with lines lc 'red' title 'Array Fit (Quadratic)',"
           "'LinkedList.dat' u 1:2 with points pt 7 lc 'blue' title 'LinkedList Insert', f_ll(x) with lines lc 'blue' title 'LinkedList Fit (Quadratic)',"
           "'DoublyLinkedList.dat' u 1:2 with points pt 7 lc 'black' title 'DoublyLinkedList Insert', f_dll(x) with lines lc 'black' title 'DoublyLinkedList Fit (Quadratic)',"
           "'Queue.dat' u 1:2 with points pt 7 lc 'green' title 'Queue Insert', f_q(x) with lines lc 'green' title 'Queue Fit (Quadratic)',"
           "'Stack.dat' u 1:2 with points pt 7 lc 'purple' title 'Stack Insert', f_s(x) with lines lc 'purple' title 'Stack Fit (Linear)',"
           "'HashTable.dat' u 1:2 with points pt 7 lc 'orange' title 'HashTable Insert', f_ht(x) with lines lc 'orange' title 'HashTable Fit (N log N)',"
           "'BinarySearchTree.dat' u 1:2 with points pt 7 lc 'gray' title 'BinarySearchTree Insert', f_bst(x) with lines lc 'gray' title 'BinarySearchTree Fit (Logarithmic)';"
           "quit\"");

    return 0;
}