/*
Author: Gabriel Goulart Müller
Data 25/07/2026

Generic Types - Linked List
*/
#pragma once
#include "../common.hpp"

template<typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next = nullptr;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr; // keeps addLast O(1)
    int currentSize = 0;

public:
    LinkedList() : head(nullptr), tail(nullptr), currentSize(0) {}

    ~LinkedList() {
        clear();
    }

    // Get size
    int size() const { return currentSize; }
    bool isEmpty() const { return currentSize == 0; }

    // Get first element
    T& first() {
        if (isEmpty())
            throw std::out_of_range("List is empty");
        return head->data;
    }

    const T& first() const {
        if (isEmpty())
            throw std::out_of_range("List is empty");
        return head->data;
    }

    // Add element at beginning (prepend)
    T* addFirst(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        if (!tail) tail = newNode;
        currentSize++;
        return &head->data;
    }

    // Remove first element
    void removeFirst() {
        if (isEmpty())
            throw std::out_of_range("List is empty");
        Node* temp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete temp;
        currentSize--;
    }

    // Add element at end (append)
    T* addLast(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty())
            head = newNode;
        else
            tail->next = newNode;
        tail = newNode;
        currentSize++;
        return &newNode->data;
    }

    // Remove last element
    void removeLast() {
        if (isEmpty())
            throw std::out_of_range("List is empty");
        if (head->next == nullptr) {
            delete head;
            head = tail = nullptr;
            currentSize--;
            return;
        }
        Node* current = head;
        while (current->next->next != nullptr) {
            current = current->next;
        }
        delete current->next;
        current->next = nullptr;
        tail = current;
        currentSize--;
    }

    // Linear search - returns pointer to data or nullptr
    T* search(const T& value) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == value)
                return &current->data;
            current = current->next;
        }
        return nullptr;
    }

    // Find and remove element (using equality operator)
    bool remove(const T& value) {
        if (isEmpty())
            return false;
        
        // Check if it's the head
        if (head->data == value) {
            removeFirst();
            return true;
        }
        
        Node* current = head;
        while (current->next != nullptr) {
            if (current->next->data == value) {
                Node* temp = current->next;
                current->next = temp->next;
                if (temp == tail) tail = current;
                delete temp;
                currentSize--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Access element by index
    T& at(int index) {
        if (index < 0 || index >= currentSize)
            throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    const T& at(int index) const {
        if (index < 0 || index >= currentSize)
            throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    T& operator[](int index) {
        return at(index);
    }

    const T& operator[](int index) const {
        return at(index);
    }

    // Insert at specific index
    T* insert(const T& value, int index) {
        if (index < 0 || index > currentSize)
            throw std::out_of_range("Index out of range");
        
        if (index == 0)
            return addFirst(value);
        
        Node* current = head;
        for (int i = 0; i < index - 1; ++i) {
            current = current->next;
        }
        
        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
        if (current == tail) tail = newNode;
        currentSize++;
        return &newNode->data;
    }

    // Remove at specific index
    void removeAt(int index) {
        if (index < 0 || index >= currentSize)
            throw std::out_of_range("Index out of range");
        
        if (index == 0) {
            removeFirst();
            return;
        }
        
        Node* current = head;
        for (int i = 0; i < index - 1; ++i) {
            current = current->next;
        }
        Node* temp = current->next;
        current->next = temp->next;
        if (temp == tail) tail = current;
        delete temp;
        currentSize--;
    }

    // Clear the entire list
    void clear() {
        while (!isEmpty()) {
            removeFirst();
        }
    }

    // Visitor pattern
    void visit(std::function<void(const T&)> func) const {
        Node* current = head;
        while (current != nullptr) {
            func(current->data);
            current = current->next;
        }
    }

    // Print to output stream
    friend std::ostream& operator<<(std::ostream& os, const LinkedList& list) {
        os << "[";
        Node* current = list.head;
        bool first = true;
        while (current != nullptr) {
            if (!first) os << ", ";
            os << current->data;
            current = current->next;
            first = false;
        }
        os << "]";
        return os;
    }
};