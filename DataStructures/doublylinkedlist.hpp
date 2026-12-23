/*
Author: Gabriel Goulart Müller
Data 29/07/2026

Generic Types - Doubly Linked List
*/
#pragma once
#include "../common.hpp"
#include <stdexcept>
#include <functional>

template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next = nullptr;
        Node* prev = nullptr;
        Node(const T& value) : data(value) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int currentSize = 0;

public:
    DoublyLinkedList() = default;

    ~DoublyLinkedList() {
        clear();
    }

    int size() const { return currentSize; }
    bool isEmpty() const { return currentSize == 0; }

    void addFirst(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        currentSize++;
    }

    void addLast(const T& value) {
        if (isEmpty()) {
            addFirst(value);
            return;
        }
        Node* newNode = new Node(value);
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
        currentSize++;
    }

    void insert(int index, const T& value) {
        if (index < 0 || index > currentSize) {
            throw std::out_of_range("Index out of bounds");
        }
        if (index == 0) {
            addFirst(value);
            return;
        }
        if (index == currentSize) {
            addLast(value);
            return;
        }
        Node* newNode = new Node(value);
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
        currentSize++;
    }

    void removeFirst() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }
        Node* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        currentSize--;
    }

    void removeLast() {
        if (isEmpty()) {
            throw std::out_of_range("List is empty");
        }
        if (head == tail) {
            removeFirst();
            return;
        }
        Node* temp = tail;
        tail = tail->prev;
        tail->next = nullptr;
        delete temp;
        currentSize--;
    }

    // Linear search from the head
    Node* search(const T& value) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == value) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    // Returns a pointer to the data, or nullptr if not found
    T* find(const T& value) const {
        Node* node = search(value);
        return (node) ? &node->data : nullptr;
    }


    bool remove(const T& value) {
        Node* nodeToRemove = search(value);
        if (nodeToRemove == nullptr) {
            return false;
        }
        if (nodeToRemove == head) {
            removeFirst();
        } else if (nodeToRemove == tail) {
            removeLast();
        } else {
            nodeToRemove->prev->next = nodeToRemove->next;
            nodeToRemove->next->prev = nodeToRemove->prev;
            delete nodeToRemove;
            currentSize--;
        }
        return true;
    }

    void clear() {
        while (!isEmpty()) {
            removeFirst();
        }
    }

    void visit(std::function<void(const T&)> func) const {
        Node* current = head;
        while (current != nullptr) {
            func(current->data);
            current = current->next;
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const DoublyLinkedList& list) {
        os << "[";
        Node* current = list.head;
        while (current != nullptr) {
            os << current->data;
            if (current->next != nullptr) {
                os << ", ";
            }
            current = current->next;
        }
        os << "]";
        return os;
    }
};
