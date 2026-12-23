/*
Pathfinding and graph traversal algorithms operating on Graph (DataStructures/graph.hpp).
Unreachable vertices have distance INF and parent -1.
*/
#pragma once
#include "../DataStructures/graph.hpp"
#include <algorithm>
#include <cmath>
#include <deque>
#include <functional>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>

namespace pathfinding {

const double INF = std::numeric_limits<double>::infinity();

struct ShortestPaths {
    std::vector<double> distance;
    std::vector<int> parent;
    bool negativeCycle = false; // only set by bellmanFord

    // Empty if unreachable; paths are undefined when a reachable negative cycle exists.
    std::vector<int> pathTo(int target) const {
        std::vector<int> path;
        if (target < 0 || target >= static_cast<int>(distance.size()) || distance[target] == INF)
            return path;
        if (negativeCycle)
            throw std::logic_error("Paths are undefined when a reachable negative cycle exists");
        for (int v = target; v != -1; v = parent[v]) path.push_back(v);
        std::reverse(path.begin(), path.end());
        return path;
    }
};

typedef std::function<double(int)> Heuristic;

// Best-first search shared by Dijkstra (no goal, zero heuristic) and A* (goal + heuristic).
// Stops early when `goal` is popped. Weights must be non-negative.
inline ShortestPaths bestFirst(const Graph& g, int source, int goal, const Heuristic& h) {
    int n = g.vertexCount();
    if (source < 0 || source >= n || goal >= n) throw std::out_of_range("Vertex out of range");
    ShortestPaths r;
    r.distance.assign(n, INF);
    r.parent.assign(n, -1);
    typedef std::tuple<double, double, int> Item; // (f = g + h, g, vertex)
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> open;
    r.distance[source] = 0;
    open.push(Item(source == goal ? 0 : h(source), 0, source));
    while (!open.empty()) {
        double cost = std::get<1>(open.top());
        int u = std::get<2>(open.top());
        open.pop();
        if (cost > r.distance[u]) continue; // stale queue entry
        if (u == goal) break;
        for (const Graph::Edge& e : g.neighbors(u)) {
            if (e.weight < 0) throw std::invalid_argument("Negative weights need bellmanFord");
            double next = cost + e.weight;
            if (next < r.distance[e.to]) {
                r.distance[e.to] = next;
                r.parent[e.to] = u;
                open.push(Item(next + (e.to == goal ? 0 : h(e.to)), next, e.to));
            }
        }
    }
    return r;
}

inline ShortestPaths dijkstra(const Graph& g, int source) {
    return bestFirst(g, source, -1, [](int) { return 0.0; });
}

// A* path from source to goal (empty if unreachable); h must be admissible for optimality.
// The goal estimate is normalized to zero.
inline std::vector<int> aStar(const Graph& g, int source, int goal, const Heuristic& h,
                              double* cost = nullptr) {
    if (goal < 0 || goal >= g.vertexCount()) throw std::out_of_range("Goal out of range");
    ShortestPaths r = bestFirst(g, source, goal, h);
    if (cost) *cost = r.distance[goal];
    return r.pathTo(goal);
}

// Handles negative weights; sets negativeCycle if a cycle reachable from source is negative.
// Throws on reachable non-finite weights or arithmetic overflow. Distances are provisional
// when negativeCycle is true and out-of-range values are clamped; otherwise
// an unrepresentable result throws.
inline ShortestPaths bellmanFord(const Graph& g, int source) {
    int n = g.vertexCount();
    if (source < 0 || source >= n) throw std::out_of_range("Source out of range");
    ShortestPaths r;
    r.parent.assign(n, -1);
    const long double wideInf = std::numeric_limits<long double>::infinity();
    std::vector<long double> distance(n, wideInf);
    distance[source] = 0;
    for (int pass = 0; pass < n; ++pass) {
        bool changed = false;
        for (int u = 0; u < n; ++u) {
            if (distance[u] == wideInf) continue;
            for (const Graph::Edge& e : g.neighbors(u)) {
                if (!std::isfinite(e.weight))
                    throw std::invalid_argument("Bellman-Ford requires finite weights");
                long double next = distance[u] + static_cast<long double>(e.weight);
                if (!std::isfinite(next))
                    throw std::overflow_error("Bellman-Ford distance overflow");
                if (next < distance[e.to]) {
                    distance[e.to] = next;
                    r.parent[e.to] = u;
                    changed = true;
                }
            }
        }
        if (!changed) break;
        if (pass == n - 1) r.negativeCycle = true;
    }
    const long double maxDistance = std::numeric_limits<double>::max();
    for (long double d : distance) {
        if (d == wideInf) {
            r.distance.push_back(INF);
        } else if (d > maxDistance || d < -maxDistance) {
            if (!r.negativeCycle)
                throw std::overflow_error("Bellman-Ford distance is not representable");
            r.distance.push_back(d < 0 ? -std::numeric_limits<double>::max()
                                       : std::numeric_limits<double>::max());
        } else {
            r.distance.push_back(static_cast<double>(d));
        }
    }
    return r;
}

// BFS and DFS differ only in which end of the frontier is popped, so they share one walk.
inline std::vector<int> walk(const Graph& g, int start, bool depthFirst) {
    if (start < 0 || start >= g.vertexCount()) throw std::out_of_range("Start out of range");
    std::vector<int> order;
    std::vector<bool> seen(g.vertexCount(), false);
    std::deque<int> frontier(1, start);
    while (!frontier.empty()) {
        int u = depthFirst ? frontier.back() : frontier.front();
        depthFirst ? frontier.pop_back() : frontier.pop_front();
        if (seen[u]) continue;
        seen[u] = true;
        order.push_back(u);
        const std::vector<Graph::Edge>& adj = g.neighbors(u);
        for (size_t i = 0; i < adj.size(); ++i) // reversed for DFS so neighbors pop in insertion order
            frontier.push_back(adj[depthFirst ? adj.size() - 1 - i : i].to);
    }
    return order;
}

inline std::vector<int> breadthFirstSearch(const Graph& g, int start) { return walk(g, start, false); }
inline std::vector<int> depthFirstSearch(const Graph& g, int start) { return walk(g, start, true); }

} // namespace pathfinding
