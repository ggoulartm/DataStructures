// array.cpp
// Author: Gabriel Goulart Müller
// Date: 25/07/2026
//  This file is part of the project "Learning Algorithms".
#pragma once
#include "../common.hpp"
template<typename T, int N>
class Array {
private:
    T* data = nullptr;
    int currentSize = 0;
    int capacity = 0;

    void grow() {
        int newCapacity = capacity == 0 ? 4 : capacity * 2;
        T* newData = new T[newCapacity];
        for (int i = 0; i < currentSize; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

    void shrink() {
        if (currentSize <= capacity / 4 && capacity > 4) {
            int newCapacity = capacity / 2;
            T* newData = new T[newCapacity];
            for (int i = 0; i < currentSize; ++i)
                newData[i] = data[i];
            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
    }

public:
    Array() : data(new T[4]), currentSize(0), capacity(4) {}
    ~Array() { delete[] data; }
    int size() const { return currentSize; }
    bool isEmpty() const { return currentSize == 0; }

    void verifyIndex(int index, bool allowEnd = false) const {
        if (index < 0 || index > currentSize || (!allowEnd && index >= currentSize))
            throw std::out_of_range("Index out of range");
    }

    void shift(int index, bool right) {
        if (right) {
            for (int i = currentSize; i > index; --i) {
                data[i] = data[i - 1];
            }
        } else {
            for (int i = index; i < currentSize - 1; ++i) {
                data[i] = data[i + 1];
            }
        }
    }

    T& operator[](int index) {
        verifyIndex(index);
        return data[index];
    }

    const T& operator[](int index) const {
        verifyIndex(index);
        return data[index];
    }

    T& at(int index) {
        verifyIndex(index);
        return data[index];
    }

    T* search(const T& value) {
        for (int i = 0; i < currentSize; ++i) {
            if (data[i] == value)
                return &data[i];
        }
        return nullptr;
    }

    // At this specific index, shift all elements to the right and insert a value at a specific index
    T* insert(const T& value, int index) {
        verifyIndex(index, true);
        if (currentSize == capacity)
            grow();
        shift(index, true);
        data[index] = value;
        currentSize++;
        return &data[index];
    }

    // Remove the element at a specific index and shift all elements to the left
    T* remove(int index) {
        verifyIndex(index);
        shift(index, false);
        currentSize--;
        data[currentSize] = T(); // Reset the last element to default value
        if (currentSize <= capacity / 4 && capacity > 4)
            shrink();
        return &data[index];
    }
};