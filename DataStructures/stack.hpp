/*
Author: Gabriel Goulart Müller
Data 25/07/2026

Generic Types - Stack
*/
#pragma once
#include "../common.hpp"
#include "linkedlist.hpp"

template<typename T>
class Stack {
private:
    LinkedList<T> list;

public:
    Stack() = default;
    ~Stack() = default;

    // Returns the number of elements in the stack.
    int size() const {
        return list.size();
    }

    // Returns true if the stack is empty, false otherwise.
    bool isEmpty() const {
        return list.isEmpty();
    }

    // Adds an element to the top of the stack.
    void push(const T& value) {
        list.addFirst(value);
    }

    // Generic insert for benchmark 
    void insert(const T& value) {
        push(value);
    }

    T* search(const T& value) {
        return list.search(value);
    }
    // Removes the element from the top of the stack.
    void pop() {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        list.removeFirst();
    }

    // Returns a reference to the top element of the stack without removing it.
    T& top() {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return list.first();
    }

    // Returns a const reference to the top element of the stack without removing it.
    const T& top() const {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }
        return list.first();
    }

    // Clears all elements from the stack.
    void clear() {
        list.clear();
    }
};
