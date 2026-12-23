/*
Author: Gabriel Goulart Müller
Data 25/07/2026

Generic Types - Queue
*/
#pragma once
#include "../common.hpp"

template<typename T>
class Queue {
private:
    LinkedList<T> list;

public:
    Queue() = default;
    ~Queue() = default;

    // Returns the number of elements in the queue.
    int size() const {
        return list.size();
    }

    // Returns true if the queue is empty, false otherwise.
    bool isEmpty() const {
        return list.isEmpty();
    }

    // Adds an element to the back of the queue.
    void enqueue(const T& value) {
        list.addLast(value);
    }

    // Generic insert for benchmark compatibility
    void insert(const T& value) {
        enqueue(value);
    }

    // Search for an element in the queue. Returns a pointer to the element if found, nullptr otherwise.
    T* search(const T& value) {
        return list.search(value);
    }

    // Removes the element from the front of the queue.
    void dequeue() {
        if (isEmpty()) {
            throw std::out_of_range("Queue is empty");
        }
        list.removeFirst();
    }

    // Returns a reference to the front element of the queue without removing it.
    T& front() {
        if (isEmpty()) {
            throw std::out_of_range("Queue is empty");
        }
        return list.first();
    }

    // Returns a const reference to the front element of the queue without removing it.
    const T& front() const {
        if (isEmpty()) {
            throw std::out_of_range("Queue is empty");
        }
        return list.first();
    }

    // Clears all elements from the queue.
    void clear() {
        list.clear();
    }
};
