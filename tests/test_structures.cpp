// Tests for the LinkedList tail pointer, Queue, Stack and HashTable rehashing.
#include "test_framework.hpp"
#include "../common.hpp"

#include <map>
#include <vector>

static std::vector<int> toVector(const LinkedList<int>& l) {
    std::vector<int> out;
    l.visit([&](const int& x) { out.push_back(x); });
    return out;
}

// Each case ends by appending, which breaks if any mutation leaves the tail pointer stale.
TEST(LinkedList, TailStaysValidAfterEveryMutation) {
    typedef std::function<void(LinkedList<int>&)> Mutation;
    std::vector<Mutation> mutations = {
        [](LinkedList<int>& l) { l.removeLast(); },
        [](LinkedList<int>& l) { l.removeFirst(); l.removeFirst(); },
        [](LinkedList<int>& l) { l.remove(2); },
        [](LinkedList<int>& l) { l.removeAt(1); },
        [](LinkedList<int>& l) { l.insert(3, l.size()); },
        [](LinkedList<int>& l) { l.clear(); },
    };
    for (const Mutation& m : mutations) {
        LinkedList<int> l;
        l.addFirst(1); l.addLast(2); // addFirst on empty must also set the tail
        m(l);
        int before = l.size();
        l.addLast(99);
        EXPECT_EQ(l.size(), before + 1);
        std::vector<int> contents = toVector(l);
        EXPECT_EQ(contents.size(), static_cast<size_t>(before + 1));
        if (!contents.empty()) EXPECT_EQ(contents.back(), 99);
    }
}

TEST(Array, GrowthShrinkAndIndexBoundaries) {
    Array<int, 1> a;
    for (int i = 0; i < 65; ++i) a.insert(i, a.size());
    a.insert(-1, 0);
    a.insert(99, 33);
    EXPECT_EQ(a.size(), 67);
    EXPECT_EQ(a[0], -1);
    EXPECT_EQ(a[33], 99);
    EXPECT_EQ(a[66], 64);
    EXPECT_THROW(a.insert(1, -1), std::out_of_range);
    EXPECT_THROW(a.remove(a.size()), std::out_of_range);
    a.remove(33);
    a.remove(0);
    for (int i = 0; i < 63; ++i) a.remove(0);
    EXPECT_EQ(a.size(), 2);
    EXPECT_EQ(a[0], 63);
    EXPECT_EQ(a[1], 64);
    a.insert(65, a.size());
    EXPECT_EQ(a[2], 65);
}

TEST(DoublyLinkedList, RemoveMiddleThenBothEnds) {
    DoublyLinkedList<int> list;
    list.addLast(1); list.addLast(3); list.insert(1, 2);
    EXPECT_TRUE(list.remove(2));
    list.removeLast();
    list.addLast(4);
    list.removeFirst();
    list.addFirst(5);
    std::vector<int> values;
    list.visit([&](int value) { values.push_back(value); });
    EXPECT_EQ(values, (std::vector<int>{5, 4}));
    list.removeLast(); list.removeFirst();
    EXPECT_TRUE(list.isEmpty());
    EXPECT_THROW(list.removeLast(), std::out_of_range);
}

TEST(BinarySearchTree, RootRemovalWithDeepSuccessorAndCopy) {
    BinarySearchTree tree;
    for (int value : {10, 5, 20, 15, 17, 25}) tree.insert(value);
    tree.insert(15);
    BinarySearchTree copy(tree);
    tree.remove(10);
    tree.remove(99);
    std::vector<int> values;
    tree.inOrder([&](int value) { values.push_back(value); });
    EXPECT_EQ(values, (std::vector<int>{5, 15, 17, 20, 25}));
    EXPECT_EQ(tree.size(), 5);
    EXPECT_TRUE(copy.contains(10));
    EXPECT_EQ(copy.size(), 6);
}

TEST(LinkedList, ErrorsOnEmptyAndBadIndex) {
    LinkedList<int> l;
    EXPECT_THROW(l.removeFirst(), std::out_of_range);
    EXPECT_THROW(l.removeLast(), std::out_of_range);
    EXPECT_THROW(l.insert(1, 1), std::out_of_range);
    EXPECT_TRUE(!l.remove(1));
}

TEST(LinkedList, RandomisedAgainstVectorModel) {
    unsigned seed = 12345;
    auto rnd = [&seed]() { seed = seed * 1103515245u + 12345u; return (seed >> 16) & 0x7fff; };
    LinkedList<int> l;
    std::vector<int> model;
    for (int step = 0; step < 3000; ++step) {
        int val = rnd() % 100, idx = model.empty() ? 0 : rnd() % model.size();
        switch (rnd() % 6) {
            case 0: l.addFirst(val); model.insert(model.begin(), val); break;
            case 1: l.addLast(val); model.push_back(val); break;
            case 2: if (!model.empty()) { l.removeFirst(); model.erase(model.begin()); } break;
            case 3: if (!model.empty()) { l.removeLast(); model.pop_back(); } break;
            case 4: l.insert(val, idx); model.insert(model.begin() + idx, val); break;
            case 5: if (!model.empty()) { l.removeAt(idx); model.erase(model.begin() + idx); } break;
        }
        if (toVector(l) != model) { EXPECT_TRUE(false); return; }
    }
    l.addLast(-1);
    model.push_back(-1);
    EXPECT_EQ(toVector(l), model);
}

TEST(Queue, FifoOrderAndReuse) {
    Queue<int> q;
    for (int i = 0; i < 100; ++i) q.enqueue(i);
    for (int i = 0; i < 100; ++i) { EXPECT_EQ(q.front(), i); q.dequeue(); }
    EXPECT_THROW(q.dequeue(), std::out_of_range);
    q.enqueue(7);
    EXPECT_EQ(q.front(), 7);
}

TEST(Stack, LifoOrder) {
    Stack<int> s;
    for (int i = 0; i < 50; ++i) s.push(i);
    for (int i = 49; i >= 0; --i) { EXPECT_EQ(s.top(), i); s.pop(); }
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(HashTable, GrowthKeepsAllKeys) {
    HashTable<int, int> h(2); // tiny capacity forces many rehashes
    for (int i = 0; i < 5000; ++i) h.insert(i, i * 2);
    EXPECT_EQ(h.size(), 5000);
    for (int i = 0; i < 5000; ++i) {
        int* p = h.search(i);
        if (!p || *p != i * 2) { EXPECT_TRUE(false); return; }
    }
    EXPECT_TRUE(h.search(5000) == nullptr);
}

TEST(HashTable, UpdateRemoveAndClear) {
    HashTable<int, int> h;
    h.insert(1, 10);
    h.insert(1, 20);
    EXPECT_EQ(h.size(), 1);
    EXPECT_EQ(*h.search(1), 20);
    for (int i = 2; i < 100; ++i) h.insert(i, i);
    EXPECT_TRUE(h.remove(50) && !h.remove(50) && h.search(50) == nullptr);
    h.clear();
    EXPECT_TRUE(h.isEmpty());
}

TEST(HashTable, CollidingKeysAndBadCapacity) {
    HashTable<int, int> h(4, [](const int&) { return 0u; }); // every key collides
    for (int i = 0; i < 300; ++i) h.insert(i, -i);
    EXPECT_EQ(*h.search(299), -299);
    EXPECT_THROW((HashTable<int, int>(0)), std::invalid_argument);
}

TEST(HashTable, CollisionsSurviveGrowthRemovalAndReuse) {
    HashTable<int, int> h(2, [](const int&) { return 0u; });
    std::map<int, int> expected;
    for (int i = 0; i < 90; ++i) {
        h.insert(i, i + 100);
        expected[i] = i + 100;
    }
    for (int i = 0; i < 90; i += 3) {
        EXPECT_TRUE(h.remove(i));
        expected.erase(i);
    }
    for (int i = 0; i < 90; i += 5) {
        h.insert(i, -i);
        expected[i] = -i;
    }
    EXPECT_EQ(h.size(), static_cast<int>(expected.size()));
    for (int i = 0; i < 90; ++i) {
        int* actual = h.search(i);
        std::map<int, int>::const_iterator it = expected.find(i);
        EXPECT_EQ(actual != nullptr, it != expected.end());
        if (actual && it != expected.end()) EXPECT_EQ(*actual, it->second);
    }
    h.clear();
    h.insert(7, 42);
    EXPECT_EQ(h.size(), 1);
    EXPECT_TRUE(h.search(7) && *h.search(7) == 42);
    EXPECT_TRUE(h.search(8) == nullptr);
}
