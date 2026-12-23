/*
Graph - weighted adjacency-list graph (directed or undirected) with integer vertices 0..n-1.
*/
#pragma once
#include "../common.hpp"
#include <algorithm>
#include <vector>

class Graph {
public:
    struct Edge {
        int to;
        double weight;
    };

private:
    std::vector<std::vector<Edge>> adjacency;
    bool directed;
    int edgeCount = 0;

    void verifyVertex(int v) const {
        if (v < 0 || v >= vertexCount())
            throw std::out_of_range("Vertex out of range");
    }

    // Erases every edge to `target` from `from`'s list; returns how many were removed.
    int dropEdges(int from, int target) {
        std::vector<Edge>& list = adjacency[from];
        size_t before = list.size();
        list.erase(std::remove_if(list.begin(), list.end(),
                                  [target](const Edge& e) { return e.to == target; }),
                   list.end());
        return static_cast<int>(before - list.size());
    }

public:
    explicit Graph(int vertices = 0, bool isDirected = false)
        : adjacency(vertices), directed(isDirected) {}

    int vertexCount() const { return static_cast<int>(adjacency.size()); }
    int edgeSize() const { return edgeCount; }

    // Adds an edge (and its reverse when undirected).
    void addEdge(int from, int to, double weight = 1.0) {
        verifyVertex(from);
        verifyVertex(to);
        adjacency[from].push_back({to, weight});
        if (!directed && from != to)
            adjacency[to].push_back({from, weight});
        ++edgeCount;
    }

    bool hasEdge(int from, int to) const {
        for (const Edge& e : neighbors(from))
            if (e.to == to) return true;
        return false;
    }

    // Removes all edges from->to (and to->from when undirected). Returns true if any was removed.
    bool removeEdge(int from, int to) {
        verifyVertex(from);
        verifyVertex(to);
        int removed = dropEdges(from, to);
        if (!directed && from != to)
            dropEdges(to, from);
        edgeCount -= removed;
        return removed > 0;
    }

    const std::vector<Edge>& neighbors(int v) const {
        verifyVertex(v);
        return adjacency[v];
    }
};
