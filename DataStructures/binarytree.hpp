// binarytree.hpp
// Author: Gabriel Goulart Müller
// Date: 29/07/2026
//  This file is part of the project "Learning Algorithms".
//  Enhanced version with a base BinaryTree and a BinarySearchTree subclass,
//  including traversals, removal, and proper memory management (Rule of Five).
#pragma once
#include "../common.hpp"
#include <functional> // For std::function
#include <algorithm>  // For std::max
#include <stdexcept>  // For std::runtime_error

class BinaryTree {
public:
    // Node is public to allow users to interact with search results,
    // though they should not modify the tree structure directly.
    struct Node {
        int value;
        Node* left;
        Node* right;

        Node(int val) : value(val), left(nullptr), right(nullptr) {}
    };

protected:
    Node* root;
    int _size;

    // Recursive helper to delete all nodes
    void destroyTree(Node* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

    // Recursive helper for deep copying
    Node* copyTree(const Node* otherNode) {
        if (!otherNode) {
            return nullptr;
        }
        Node* newNode = new Node(otherNode->value);
        newNode->left = copyTree(otherNode->left);
        newNode->right = copyTree(otherNode->right);
        return newNode;
    }

    // Recursive helper for calculating height
    int heightRecursive(Node* node) const {
        if (!node) {
            return -1; // Height of an empty tree is -1
        }
        return 1 + std::max(heightRecursive(node->left), heightRecursive(node->right));
    }

    // Recursive helpers for traversals
    void preOrderRecursive(Node* node, const std::function<void(int)>& visit) const {
        if (node) {
            visit(node->value);
            preOrderRecursive(node->left, visit);
            preOrderRecursive(node->right, visit);
        }
    }

    void inOrderRecursive(Node* node, const std::function<void(int)>& visit) const {
        if (node) {
            inOrderRecursive(node->left, visit);
            visit(node->value);
            inOrderRecursive(node->right, visit);
        }
    }

    void postOrderRecursive(Node* node, const std::function<void(int)>& visit) const {
        if (node) {
            postOrderRecursive(node->left, visit);
            postOrderRecursive(node->right, visit);
            visit(node->value);
        }
    }

    // Recursive helper for searching (pre-order traversal)
    Node* generalSearchRecursive(Node* node, int value) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (node->value == value) {
            return node;
        }
        Node* foundLeft = generalSearchRecursive(node->left, value);
        if (foundLeft) {
            return foundLeft;
        }
        return generalSearchRecursive(node->right, value);
    }

public:
    BinaryTree() : root(nullptr), _size(0) {}

    // Rule of Five:
    // 1. Destructor
    virtual ~BinaryTree() {
        destroyTree(root);
    }

    // 2. Copy Constructor
    BinaryTree(const BinaryTree& other) : root(nullptr), _size(other._size) {
        root = copyTree(other.root);
    }

    // 3. Copy Assignment Operator
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            destroyTree(root);
            _size = other._size;
            root = copyTree(other.root);
        }
        return *this;
    }

    // 4. Move Constructor
    BinaryTree(BinaryTree&& other) noexcept : root(other.root), _size(other._size) {
        other.root = nullptr;
        other._size = 0;
    }

    // 5. Move Assignment Operator
    BinaryTree& operator=(BinaryTree&& other) noexcept {
        if (this != &other) {
            destroyTree(root);
            root = other.root;
            _size = other._size;
            other.root = nullptr;
            other._size = 0;
        }
        return *this;
    }

    // Public interface for tree properties
    int size() const { return _size; }
    bool isEmpty() const { return _size == 0; }
    int height() const { return heightRecursive(root); }

    // Public interface for traversals
    void preOrder(const std::function<void(int)>& visit) const {
        preOrderRecursive(root, visit);
    }

    void inOrder(const std::function<void(int)>& visit) const {
        inOrderRecursive(root, visit);
    }

    void postOrder(const std::function<void(int)>& visit) const {
        postOrderRecursive(root, visit);
    }

    // Public interface for searching
    virtual Node* search(int value) const {
        return generalSearchRecursive(root, value);
    }

    bool contains(int value) const {
        return search(value) != nullptr;
    }
};

class BinarySearchTree : public BinaryTree {
private:
    // Recursive helper for insertion
    Node* insertRecursive(Node* node, int value) {
        if (node == nullptr) {
            _size++;
            return new Node(value);
        }
        if (value < node->value) {
            node->left = insertRecursive(node->left, value);
        } else if (value > node->value) {
            node->right = insertRecursive(node->right, value);
        }
        // If value is equal, do nothing (no duplicates)
        return node;
    }

    // Recursive helper for searching
    Node* searchRecursive(Node* node, int value) const {
        if (node == nullptr || node->value == value) {
            return node;
        }
        if (value < node->value) {
            return searchRecursive(node->left, value);
        } else {
            return searchRecursive(node->right, value);
        }
    }

    // Helper to find the node with the minimum value in a subtree
    Node* findMinNode(Node* node) const {
        if (!node) return nullptr;
        while (node->left) {
            node = node->left;
        }
        return node;
    }
    
    // Helper to find the node with the maximum value in a subtree
    Node* findMaxNode(Node* node) const {
        if (!node) return nullptr;
        while (node->right) {
            node = node->right;
        }
        return node;
    }

    // Recursive helper for removal
    Node* removeRecursive(Node* node, int value) {
        if (node == nullptr) {
            return nullptr; // Value not found, tree is unchanged.
        }

        if (value < node->value) {
            node->left = removeRecursive(node->left, value);
        } else if (value > node->value) {
            node->right = removeRecursive(node->right, value);
        } else {
            // Node with value found. Time to delete.
            _size--; // Decrement size as we are sure to remove a node.
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Node with two children: Get the inorder successor (smallest in the right subtree)
            Node* temp = findMinNode(node->right);
            node->value = temp->value;

            // We need to delete the inorder successor, but we must not decrement the size again.
            // A helper function is cleaner.
            node->right = removeMinRecursive(node->right);
        }
        return node;
    }

    // Helper to remove the minimum node from a subtree (and not touch size)
    Node* removeMinRecursive(Node* node) {
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        node->left = removeMinRecursive(node->left);
        return node;
    }

public:
    BinarySearchTree() = default;
    ~BinarySearchTree() override = default;

    // Public methods for BST operations
    void insert(int value) {
        root = insertRecursive(root, value);
    }

    Node* search(int value) const override {
        return searchRecursive(root, value);
    }

    bool contains(int value) const {
        return search(value) != nullptr;
    }

    void remove(int value) {
        if (contains(value)) { // Ensure node exists to avoid wrongful size decrement
            root = removeRecursive(root, value);
        }
    }

    int findMin() const {
        Node* minNode = findMinNode(root);
        if (minNode == nullptr) {
            throw std::runtime_error("Tree is empty");
        }
        return minNode->value;
    }

    int findMax() const {
        Node* maxNode = findMaxNode(root);
        if (maxNode == nullptr) {
            throw std::runtime_error("Tree is empty");
        }
        return maxNode->value;
    }
};

class AVLTree : public BinarySearchTree {
public:
    AVLTree() = default;
    ~AVLTree() override = default;

    // AVL-specific insert, remove, and rebalancing functions would go here.
    // This class is a placeholder for a future AVL Tree implementation.
};
