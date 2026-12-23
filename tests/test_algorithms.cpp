// Tests for Graph, the sorting algorithms and the pathfinding algorithms.
#include "test_framework.hpp"
#include "../common.hpp"
#include "../Algorithms/sorting.hpp"
#include "../Algorithms/pathfinding.hpp"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <vector>

using std::vector;
using namespace pathfinding;

typedef std::function<void(vector<int>&)> IntSorter;

static vector<vector<int>> sortInputs() {
    vector<vector<int>> in;
    in.push_back({});
    in.push_back({1});
    in.push_back({2, 1});
    in.push_back({5, 5, 5, 5});                       // all equal
    in.push_back({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});    // sorted
    in.push_back({10, 9, 8, 7, 6, 5, 4, 3, 2, 1});    // reversed
    std::srand(7);
    for (int n : {33, 64, 100, 1000}) {               // around/over the Timsort run size
        vector<int> v;
        for (int i = 0; i < n; ++i) v.push_back(std::rand() % 200); // duplicates
        in.push_back(v);
    }
    return in;
}

static void runSorter(const IntSorter& sorter, bool allowNegative) {
    for (vector<int> v : sortInputs()) {
        if (allowNegative) for (int& x : v) x -= 100;
        vector<int> expected = v;
        std::sort(expected.begin(), expected.end());
        sorter(v);
        EXPECT_EQ(v, expected);
    }
}

#define SORT_TEST(name, call, neg) \
    TEST(Sorting, name) { runSorter([](vector<int>& v) { call; }, neg); }

SORT_TEST(Bubble, sorting::bubbleSort(v), true)
SORT_TEST(Selection, sorting::selectionSort(v), true)
SORT_TEST(Insertion, sorting::insertionSort(v), true)
SORT_TEST(Quick, sorting::quickSort(v), true)
SORT_TEST(Merge, sorting::mergeSort(v), true)
SORT_TEST(Heap, sorting::heapSort(v), true)
SORT_TEST(Tim, sorting::timSort(v), true)
SORT_TEST(Tree, sorting::treeSort(v), true)
SORT_TEST(Shell, sorting::shellSort(v), true)
SORT_TEST(Bucket, sorting::bucketSort(v), true)
SORT_TEST(BucketOneBucket, sorting::bucketSort(v, 1), true)
SORT_TEST(Radix, sorting::radixSort(v), false)
SORT_TEST(Counting, sorting::countingSort(v), false)

TEST(Sorting, CustomComparatorDescending) {
    vector<int> v = {3, 1, 4, 1, 5, 9, 2, 6};
    sorting::heapSort(v, std::greater<int>());
    EXPECT_EQ(v, (vector<int>{9, 6, 5, 4, 3, 2, 1, 1}));
}

TEST(Sorting, WorksOnStrings) {
    vector<std::string> v = {"pear", "apple", "fig"};
    sorting::quickSort(v);
    EXPECT_EQ(v, (vector<std::string>{"apple", "fig", "pear"}));
}

TEST(Sorting, StableSortsKeepEqualKeysInOrder) {
    typedef std::pair<int, int> P; // sort by first only
    auto byFirst = [](const P& a, const P& b) { return a.first < b.first; };
    vector<P> base;
    for (int i = 0; i < 200; ++i) base.push_back(P(i % 5, i));
    vector<P> expected = base;
    std::stable_sort(expected.begin(), expected.end(), byFirst);
    vector<P> a = base, b = base, c = base, d = base;
    sorting::mergeSort(a, byFirst);
    sorting::timSort(b, byFirst);
    sorting::insertionSort(c, byFirst);
    sorting::treeSort(d, byFirst);
    EXPECT_TRUE(a == expected);
    EXPECT_TRUE(b == expected);
    EXPECT_TRUE(c == expected);
    EXPECT_TRUE(d == expected);
}

TEST(Sorting, QuickSortAdversarialInputs) {
    vector<int> organPipe, v;
    for (int i = 0; i < 2000; ++i) organPipe.push_back(i < 1000 ? i : 2000 - i);
    v = organPipe;
    sorting::quickSort(v);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
    v.assign(50000, 1); // would hit quadratic time/deep recursion with a naive partition
    sorting::quickSort(v);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
}

TEST(Sorting, NonNegativeSortsRejectNegatives) {
    vector<int> v = {1, -1};
    EXPECT_THROW(sorting::radixSort(v), std::invalid_argument);
    EXPECT_THROW(sorting::countingSort(v), std::invalid_argument);
    EXPECT_THROW(sorting::bucketSort(v, 0), std::invalid_argument);
}

TEST(Sorting, BucketSortExtremeValues) {
    vector<int> v = {2147483647, -2147483647 - 1, 0};
    sorting::bucketSort(v);
    EXPECT_TRUE(std::is_sorted(v.begin(), v.end()));
}

TEST(Sorting, RadixHandlesLargestIntAndRepeatedDigits) {
    vector<int> v = {INT_MAX, 0, 1000000000, 10, INT_MAX, 100, 1};
    vector<int> expected = v;
    std::sort(expected.begin(), expected.end());
    sorting::radixSort(v);
    EXPECT_EQ(v, expected);
}

TEST(Sorting, CountingSortRejectsIntMaxWithoutChangingInput) {
    vector<int> v = {1, INT_MAX, 0};
    EXPECT_THROW(sorting::countingSort(v), std::length_error);
    EXPECT_EQ(v, (vector<int>{1, INT_MAX, 0}));
}

TEST(Sorting, TimRunBoundariesWithDescendingComparator) {
    for (int n : {31, 32, 33, 63, 64, 65, 127, 128, 129}) {
        vector<int> v;
        for (int i = 0; i < n; ++i) v.push_back((i * 37) % 17);
        vector<int> expected = v;
        std::stable_sort(expected.begin(), expected.end(), std::greater<int>());
        sorting::timSort(v, std::greater<int>());
        EXPECT_EQ(v, expected);
    }
}

// --- Graph ---

TEST(Graph, DirectedEdgesAndCounts) {
    Graph g(3, true);
    g.addEdge(0, 1);
    EXPECT_TRUE(g.hasEdge(0, 1) && !g.hasEdge(1, 0));
    EXPECT_EQ(g.edgeSize(), 1);
}

TEST(Graph, UndirectedEdgesAreSymmetric) {
    Graph g(3, false);
    g.addEdge(0, 1);
    EXPECT_TRUE(g.hasEdge(0, 1) && g.hasEdge(1, 0));
    EXPECT_EQ(g.edgeSize(), 1);
    EXPECT_TRUE(g.removeEdge(1, 0));
    EXPECT_TRUE(!g.hasEdge(0, 1) && !g.hasEdge(1, 0));
    EXPECT_EQ(g.edgeSize(), 0);
}

TEST(Graph, SelfLoopOnUndirectedAddedOnce) {
    Graph g(1, false);
    g.addEdge(0, 0);
    EXPECT_EQ(g.neighbors(0).size(), static_cast<size_t>(1));
    EXPECT_TRUE(g.removeEdge(0, 0));
    EXPECT_EQ(g.edgeSize(), 0);
}

TEST(Graph, ParallelEdgesRemovedWithoutAffectingOtherEdges) {
    Graph g(3, false);
    g.addEdge(0, 1, 2);
    g.addEdge(1, 0, 3);
    g.addEdge(0, 0);
    g.addEdge(1, 2);
    EXPECT_EQ(g.edgeSize(), 4);
    EXPECT_TRUE(g.removeEdge(1, 0));
    EXPECT_EQ(g.edgeSize(), 2);
    EXPECT_TRUE(!g.hasEdge(0, 1) && !g.hasEdge(1, 0));
    EXPECT_TRUE(g.hasEdge(0, 0) && g.hasEdge(1, 2));
    EXPECT_TRUE(!g.removeEdge(0, 1));
    EXPECT_EQ(g.edgeSize(), 2);
}

TEST(Graph, ErrorsAndWeights) {
    Graph g(2);
    g.addEdge(0, 1, 2.5);
    EXPECT_EQ(g.neighbors(0)[0].weight, 2.5);
    EXPECT_THROW(g.addEdge(0, 5), std::out_of_range);
    EXPECT_THROW(g.neighbors(-1), std::out_of_range);
    EXPECT_TRUE(!g.removeEdge(0, 0)); // missing edge: no throw, returns false
}

// --- Pathfinding ---

// Classic example: shortest 0->4 is 0-2-5-4 with cost 20.
static Graph sampleGraph() {
    Graph g(6, true);
    g.addEdge(0, 1, 7); g.addEdge(0, 2, 9); g.addEdge(0, 5, 14);
    g.addEdge(1, 2, 10); g.addEdge(1, 3, 15); g.addEdge(2, 3, 11);
    g.addEdge(2, 5, 2); g.addEdge(3, 4, 6); g.addEdge(5, 4, 9);
    return g;
}

TEST(Pathfinding, DijkstraDistancesAndPath) {
    ShortestPaths r = dijkstra(sampleGraph(), 0);
    EXPECT_EQ(r.distance[4], 20.0);
    EXPECT_EQ(r.pathTo(4), (vector<int>{0, 2, 5, 4}));
    EXPECT_EQ(r.pathTo(0), (vector<int>{0}));
}

TEST(Pathfinding, DijkstraUnreachable) {
    Graph g(3, true);
    g.addEdge(0, 1);
    ShortestPaths r = dijkstra(g, 0);
    EXPECT_EQ(r.distance[2], INF);
    EXPECT_TRUE(r.pathTo(2).empty());
}

TEST(Pathfinding, DijkstraRejectsNegativeWeights) {
    Graph g(2, true);
    g.addEdge(0, 1, -1);
    EXPECT_THROW(dijkstra(g, 0), std::invalid_argument);
}

TEST(Pathfinding, BellmanFordMatchesDijkstra) {
    Graph g = sampleGraph();
    ShortestPaths a = dijkstra(g, 0), b = bellmanFord(g, 0);
    EXPECT_TRUE(a.distance == b.distance && !b.negativeCycle);
}

TEST(Pathfinding, BellmanFordNegativeEdgesAndCycle) {
    Graph g(3, true);
    g.addEdge(0, 1, 4); g.addEdge(1, 2, -2);
    EXPECT_EQ(bellmanFord(g, 0).distance[2], 2.0);
    g.addEdge(2, 1, 1); // 1->2->1 totals -1
    EXPECT_TRUE(bellmanFord(g, 0).negativeCycle);
}

TEST(Pathfinding, NegativeCyclePathReconstructionIsRejected) {
    Graph g(4, true);
    g.addEdge(0, 1, 4); g.addEdge(1, 2, -2); g.addEdge(2, 1, 1);
    ShortestPaths result = bellmanFord(g, 0);
    EXPECT_TRUE(result.negativeCycle);
    EXPECT_THROW(result.pathTo(1), std::logic_error);
    EXPECT_TRUE(result.pathTo(3).empty());
}

TEST(Pathfinding, BellmanFordDetectsLargeNegativeCycle) {
    Graph g(3, true);
    g.addEdge(0, 1, -1e308); g.addEdge(1, 2, -1e308); g.addEdge(2, 0, -1e308);
    if (std::numeric_limits<long double>::max() / static_cast<long double>(1e308) > 10) {
        ShortestPaths result = bellmanFord(g, 0);
        EXPECT_TRUE(result.negativeCycle);
        EXPECT_THROW(result.pathTo(2), std::logic_error);
    } else {
        EXPECT_THROW(bellmanFord(g, 0), std::overflow_error);
    }
}

TEST(Pathfinding, BellmanFordRejectsUnrepresentableFiniteDistance) {
    Graph g(3, true);
    g.addEdge(0, 1, -1e308); g.addEdge(1, 2, -1e308);
    EXPECT_THROW(bellmanFord(g, 0), std::overflow_error);
}

TEST(Pathfinding, BellmanFordRejectsNonFiniteWeights) {
    Graph g(2, true);
    g.addEdge(0, 1, -INF);
    EXPECT_THROW(bellmanFord(g, 0), std::invalid_argument);
}

TEST(Pathfinding, BellmanFordIgnoresUnreachableNegativeCycle) {
    Graph g(5, true);
    g.addEdge(0, 1, 2);
    g.addEdge(2, 3, -2);
    g.addEdge(3, 2, 1);
    ShortestPaths result = bellmanFord(g, 0);
    EXPECT_TRUE(!result.negativeCycle);
    EXPECT_EQ(result.distance[1], 2.0);
    EXPECT_EQ(result.distance[2], INF);
    EXPECT_TRUE(result.pathTo(3).empty());
}

TEST(Pathfinding, ReopeningNodeWithInconsistentAdmissibleHeuristic) {
    Graph g(4, true);
    g.addEdge(0, 1, 3);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 1, 1);
    g.addEdge(1, 3, 3);
    g.addEdge(2, 3, 100);
    const double estimates[] = {0, 0, 4, 0};
    double cost = 0;
    vector<int> path = aStar(g, 0, 3, [&](int v) { return estimates[v]; }, &cost);
    EXPECT_EQ(cost, 5.0);
    EXPECT_EQ(path, (vector<int>{0, 2, 1, 3}));
}

TEST(Pathfinding, ZeroWeightCycleAndSourceEqualsGoal) {
    Graph g(3, true);
    g.addEdge(0, 1, 0);
    g.addEdge(1, 0, 0);
    g.addEdge(1, 2, 1);
    ShortestPaths result = dijkstra(g, 0);
    EXPECT_EQ(result.pathTo(2), (vector<int>{0, 1, 2}));
    EXPECT_EQ(result.distance[2], 1.0);
    double cost = -1;
    EXPECT_EQ(aStar(g, 0, 0, [](int) { return 0.0; }, &cost), (vector<int>{0}));
    EXPECT_EQ(cost, 0.0);
}

TEST(Pathfinding, AStarMatchesDijkstraWithZeroHeuristic) {
    Graph g = sampleGraph();
    double cost = 0;
    vector<int> p = aStar(g, 0, 4, [](int) { return 0.0; }, &cost);
    EXPECT_EQ(cost, 20.0);
    EXPECT_EQ(p, (vector<int>{0, 2, 5, 4}));
}

TEST(Pathfinding, AStarHandlesNegativeGoalHeuristic) {
    Graph g(3, true);
    g.addEdge(0, 2, 10); g.addEdge(0, 1, 1); g.addEdge(1, 2, 1);
    double cost = 0;
    vector<int> path = aStar(g, 0, 2, [](int v) { return v == 2 ? -100.0 : 0.0; }, &cost);
    EXPECT_EQ(cost, 2.0);
    EXPECT_EQ(path, (vector<int>{0, 1, 2}));
}

TEST(Pathfinding, AStarOnGridWithManhattanHeuristic) {
    const int W = 20, H = 20;
    Graph g(W * H, false);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            if (x + 1 < W) g.addEdge(y * W + x, y * W + x + 1);
            if (y + 1 < H) g.addEdge(y * W + x, (y + 1) * W + x);
        }
    int goal = H * W - 1;
    double cost = 0;
    vector<int> p = aStar(g, 0, goal, [=](int v) { return (W - 1 - v % W) + (H - 1 - v / W); }, &cost);
    EXPECT_EQ(cost, 38.0);
    EXPECT_EQ(p.size(), static_cast<size_t>(39));
    EXPECT_EQ(dijkstra(g, 0).distance[goal], 38.0);
}

TEST(Pathfinding, AStarUnreachableAndErrors) {
    Graph g(2, true);
    double cost = 0;
    EXPECT_TRUE(aStar(g, 0, 1, [](int) { return 0.0; }, &cost).empty());
    EXPECT_EQ(cost, INF);
    EXPECT_THROW(aStar(g, 0, 9, [](int) { return 0.0; }), std::out_of_range);
}

TEST(Pathfinding, TraversalOrders) {
    Graph g(5, false);
    g.addEdge(0, 1); g.addEdge(0, 2); g.addEdge(1, 3); g.addEdge(2, 3); g.addEdge(3, 4);
    EXPECT_EQ(breadthFirstSearch(g, 0), (vector<int>{0, 1, 2, 3, 4}));
    EXPECT_EQ(depthFirstSearch(g, 0), (vector<int>{0, 1, 3, 2, 4}));
    EXPECT_THROW(breadthFirstSearch(g, 9), std::out_of_range);
}

TEST(Pathfinding, TraversalsOnlyVisitReachableAndHandleCycles) {
    Graph g(4, true);
    g.addEdge(0, 1); g.addEdge(1, 0); g.addEdge(1, 1); // cycle + self loop; 2,3 isolated
    EXPECT_EQ(breadthFirstSearch(g, 0), (vector<int>{0, 1}));
    EXPECT_EQ(depthFirstSearch(g, 0), (vector<int>{0, 1}));
}

TEST(Pathfinding, DeepGraphDoesNotOverflowStack) {
    const int N = 200000; // a long chain would blow a recursive DFS
    Graph g(N, true);
    for (int i = 0; i + 1 < N; ++i) g.addEdge(i, i + 1);
    EXPECT_EQ(depthFirstSearch(g, 0).size(), static_cast<size_t>(N));
}
