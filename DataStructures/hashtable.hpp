/*
Author: Gabriel Goulart Müller
Data 26/07/2026

Generic Types - HashTable
*/
#pragma once
#include "../common.hpp"
#include "linkedlist.hpp"
#include <vector>
#include <functional>
#include <optional>

template<typename K, typename V>
class HashTable {
private:
    struct Pair {
        K key;
        V value;

        // Equality comparison needed for LinkedList's search/remove
        bool operator==(const Pair& other) const {
            return key == other.key;
        }
    };

    std::vector<LinkedList<Pair>> table;
    int currentSize;
    std::function<unsigned int(const K&)> hashFunction;

    unsigned int getBucketIndex(const K& key) const {
        if (table.empty()) {
            return 0;
        }
        return hashFunction(key) % table.size();
    }

    // Doubles the bucket count so chains stay short (keeps average operations O(1)).
    void rehash() {
        std::vector<LinkedList<Pair>> bigger(table.size() * 2);
        for (auto& bucket : table) {
            bucket.visit([&](const Pair& p) {
                bigger[hashFunction(p.key) % bigger.size()].addFirst(p);
            });
        }
        table.swap(bigger); // swapping vectors never copies the lists
    }

public:
    // Constructor
    HashTable(int initialCapacity = 16, std::function<unsigned int(const K&)> hasher = std::hash<K>{})
        : table(initialCapacity), currentSize(0), hashFunction(hasher) {
        if (initialCapacity <= 0) {
            throw std::invalid_argument("Capacity must be positive.");
        }
    }

    ~HashTable() = default;

    // Returns the number of elements.
    int size() const {
        return currentSize;
    }

    // Returns true if the hash table is empty.
    bool isEmpty() const {
        return currentSize == 0;
    }

    // Inserts a key-value pair. If the key already exists, its value is updated.
    void insert(const K& key, const V& value) {
        unsigned int bucketIndex = getBucketIndex(key);
        LinkedList<Pair>& bucket = table[bucketIndex];

        Pair* existingPair = bucket.search({key, value});

        if (existingPair) {
            // Key already exists, update value
            existingPair->value = value;
        } else {
            // Key does not exist, add new pair
            bucket.addFirst({key, value});
            currentSize++;
            if (currentSize > static_cast<int>(table.size()) * 3 / 4)
                rehash();
        }
    }

    // Searches for a key and returns a pointer to its value if found, otherwise nullptr.
    V* search(const K& key) {
        unsigned int bucketIndex = getBucketIndex(key);
        LinkedList<Pair>& bucket = table[bucketIndex];
        
        Pair* foundPair = bucket.search({key, {}}); // Value in pair is dummy
        if (foundPair) {
            return &foundPair->value;
        }
        return nullptr;
    }

    // Removes a key-value pair. Returns true if removal was successful.
    bool remove(const K& key) {
        unsigned int bucketIndex = getBucketIndex(key);
        LinkedList<Pair>& bucket = table[bucketIndex];

        if (bucket.remove({key, {}})) { // Value in pair is dummy
            currentSize--;
            return true;
        }
        return false;
    }

    // Clears all elements from the hash table.
    void clear() {
        for (auto& bucket : table) {
            bucket.clear();
        }
        currentSize = 0;
    }
};