/*
Sorting algorithms. The templated sorts order a std::vector<T> in place (ascending by Compare).
Counting and radix sort work on non-negative ints; bucket sort on any ints.
*/
#pragma once
#include <algorithm>
#include <functional>
#include <limits>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sorting {

namespace detail {

template<typename T, typename Compare>
void insertionRange(std::vector<T>& v, int lo, int hi, Compare cmp) { // inclusive bounds
    for (int i = lo + 1; i <= hi; ++i) {
        T key = v[i];
        int j = i - 1;
        while (j >= lo && cmp(key, v[j])) { v[j + 1] = v[j]; --j; }
        v[j + 1] = key;
    }
}

template<typename T, typename Compare>
void mergeRanges(std::vector<T>& v, std::vector<T>& tmp, int lo, int mid, int hi, Compare cmp) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = cmp(v[j], v[i]) ? v[j++] : v[i++]; // stable
    while (i <= mid) tmp[k++] = v[i++];
    while (j <= hi) tmp[k++] = v[j++];
    for (k = lo; k <= hi; ++k) v[k] = tmp[k];
}

template<typename T, typename Compare>
void mergeRec(std::vector<T>& v, std::vector<T>& tmp, int lo, int hi, Compare cmp) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    mergeRec(v, tmp, lo, mid, cmp);
    mergeRec(v, tmp, mid + 1, hi, cmp);
    mergeRanges(v, tmp, lo, mid, hi, cmp);
}

template<typename T, typename Compare>
void quickRec(std::vector<T>& v, int lo, int hi, Compare cmp) {
    if (lo >= hi) return;
    T pivot = v[lo + (hi - lo) / 2];
    int i = lo, j = hi;
    while (i <= j) { // Hoare partition
        while (cmp(v[i], pivot)) ++i;
        while (cmp(pivot, v[j])) --j;
        if (i <= j) std::swap(v[i++], v[j--]);
    }
    quickRec(v, lo, j, cmp);
    quickRec(v, i, hi, cmp);
}

template<typename T, typename Compare>
void siftDown(std::vector<T>& v, int root, int n, Compare cmp) {
    while (2 * root + 1 < n) {
        int child = 2 * root + 1;
        if (child + 1 < n && cmp(v[child], v[child + 1])) ++child;
        if (!cmp(v[root], v[child])) return;
        std::swap(v[root], v[child]);
        root = child;
    }
}

} // namespace detail

template<typename T, typename Compare = std::less<T>>
void bubbleSort(std::vector<T>& v, Compare cmp = Compare()) {
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < v.size() - i; ++j)
            if (cmp(v[j + 1], v[j])) { std::swap(v[j], v[j + 1]); swapped = true; }
        if (!swapped) break;
    }
}

template<typename T, typename Compare = std::less<T>>
void selectionSort(std::vector<T>& v, Compare cmp = Compare()) {
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        size_t m = i;
        for (size_t j = i + 1; j < v.size(); ++j)
            if (cmp(v[j], v[m])) m = j;
        if (m != i) std::swap(v[i], v[m]);
    }
}

template<typename T, typename Compare = std::less<T>>
void insertionSort(std::vector<T>& v, Compare cmp = Compare()) {
    if (v.size() > 1) detail::insertionRange(v, 0, static_cast<int>(v.size()) - 1, cmp);
}

template<typename T, typename Compare = std::less<T>>
void mergeSort(std::vector<T>& v, Compare cmp = Compare()) {
    if (v.size() < 2) return;
    std::vector<T> tmp(v.size());
    detail::mergeRec(v, tmp, 0, static_cast<int>(v.size()) - 1, cmp);
}

template<typename T, typename Compare = std::less<T>>
void quickSort(std::vector<T>& v, Compare cmp = Compare()) {
    if (v.size() > 1) detail::quickRec(v, 0, static_cast<int>(v.size()) - 1, cmp);
}

template<typename T, typename Compare = std::less<T>>
void heapSort(std::vector<T>& v, Compare cmp = Compare()) {
    int n = static_cast<int>(v.size());
    for (int i = n / 2 - 1; i >= 0; --i) detail::siftDown(v, i, n, cmp);
    for (int end = n - 1; end > 0; --end) {
        std::swap(v[0], v[end]);
        detail::siftDown(v, 0, end, cmp);
    }
}

// Simplified Timsort: insertion-sort fixed-size runs, then merge runs bottom-up.
template<typename T, typename Compare = std::less<T>>
void timSort(std::vector<T>& v, Compare cmp = Compare()) {
    const int RUN = 32;
    int n = static_cast<int>(v.size());
    if (n < 2) return;
    for (int lo = 0; lo < n; lo += RUN)
        detail::insertionRange(v, lo, std::min(lo + RUN - 1, n - 1), cmp);
    std::vector<T> tmp(v.size());
    for (int size = RUN; size < n; size *= 2) {
        for (int lo = 0; lo < n - size; lo += 2 * size) {
            int mid = lo + size - 1;
            int hi = std::min(lo + 2 * size - 1, n - 1);
            detail::mergeRanges(v, tmp, lo, mid, hi, cmp);
        }
    }
}

// Tree sort: insert into a balanced BST (std::multiset), then read back in order. Stable.
template<typename T, typename Compare = std::less<T>>
void treeSort(std::vector<T>& v, Compare cmp = Compare()) {
    std::multiset<T, Compare> tree(v.begin(), v.end(), cmp);
    std::copy(tree.begin(), tree.end(), v.begin());
}

template<typename T, typename Compare = std::less<T>>
void shellSort(std::vector<T>& v, Compare cmp = Compare()) {
    int n = static_cast<int>(v.size());
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            T tmp = v[i];
            int j = i;
            while (j >= gap && cmp(tmp, v[j - gap])) { v[j] = v[j - gap]; j -= gap; }
            v[j] = tmp;
        }
    }
}

// Counting sort for non-negative integers below INT_MAX.
inline void countingSort(std::vector<int>& v) {
    if (v.empty()) return;
    if (*std::min_element(v.begin(), v.end()) < 0)
        throw std::invalid_argument("countingSort requires non-negative values");
    int maxVal = *std::max_element(v.begin(), v.end());
    if (maxVal == std::numeric_limits<int>::max())
        throw std::length_error("countingSort does not support INT_MAX");
    std::vector<size_t> count(static_cast<size_t>(maxVal) + 1, 0);
    for (int x : v) ++count[x];
    size_t k = 0;
    for (int val = 0; val <= maxVal; ++val)
        for (size_t c = 0; c < count[val]; ++c) v[k++] = val;
}

// LSD radix sort (base 10) for non-negative integers.
inline void radixSort(std::vector<int>& v) {
    if (v.empty()) return;
    if (*std::min_element(v.begin(), v.end()) < 0)
        throw std::invalid_argument("radixSort requires non-negative values");
    int maxVal = *std::max_element(v.begin(), v.end());
    std::vector<int> out(v.size());
    for (long long exp = 1; maxVal / exp > 0; exp *= 10) {
        int count[10] = {0};
        for (int x : v) ++count[(x / exp) % 10];
        for (int d = 1; d < 10; ++d) count[d] += count[d - 1];
        for (size_t i = v.size(); i-- > 0;) out[--count[(v[i] / exp) % 10]] = v[i];
        v = out;
    }
}

// Bucket sort for integers (negatives allowed); each bucket is insertion sorted.
inline void bucketSort(std::vector<int>& v, int bucketCount = 10) {
    if (v.size() < 2) return;
    if (bucketCount <= 0) throw std::invalid_argument("bucketCount must be positive");
    int lo = *std::min_element(v.begin(), v.end());
    int hi = *std::max_element(v.begin(), v.end());
    if (lo == hi) return;
    long long range = static_cast<long long>(hi) - lo + 1;
    std::vector<std::vector<int>> buckets(bucketCount);
    for (int x : v)
        buckets[static_cast<size_t>((static_cast<long long>(x) - lo) * bucketCount / range)].push_back(x);
    size_t k = 0;
    for (auto& b : buckets) {
        insertionSort(b);
        for (int x : b) v[k++] = x;
    }
}

} // namespace sorting
