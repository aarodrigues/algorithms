#include <algorithm>
#include <set>
#include <vector>

#include "test_helpers.hpp"
#include "dfs.hpp"

using test_helpers::captureStdout;

// deepFirtSearch() also logs each step; captureStdout keeps that out of the test output.
std::vector<int> dfsFrom(Graph<int> &graph, int start) {
    std::vector<int> path;
    captureStdout([&] { path = graph.deepFirtSearch(start); });
    return path;
}

TEST(DepthFirstSearch, FollowsAChainToTheEnd) {
    Graph<int> graph;
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    EXPECT_EQ(dfsFrom(graph, 0), (std::vector<int>{0, 1, 2, 3}));
}

TEST(DepthFirstSearch, VisitsEachReachableVertexOnce) {
    Graph<int> graph;
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 0);
    graph.addEdge(4, 5);  // unreachable from 0
    const auto path = dfsFrom(graph, 0);
    ASSERT_EQ(path.size(), 4u);
    EXPECT_EQ(path.front(), 0);
    EXPECT_EQ(std::set<int>(path.begin(), path.end()), (std::set<int>{0, 1, 2, 3}));
}

// True if `path` is an order a depth-first search could produce from path[0].
// DFS may pick neighbours in any order, but it may only backtrack from a
// vertex once all of that vertex's neighbours have been visited.
static bool isDepthFirstOrder(const std::vector<std::pair<int, int>> &edges,
                              const std::vector<int> &path) {
    auto hasEdge = [&](int from, int to) {
        return std::find(edges.begin(), edges.end(), std::make_pair(from, to)) != edges.end();
    };
    std::set<int> visited = {path[0]};
    auto hasUnvisitedNeighbour = [&](int v) {
        for (const auto &[from, to] : edges)
            if (from == v && !visited.count(to)) return true;
        return false;
    };
    std::vector<int> active = {path[0]};  // the current chain from the start
    for (size_t i = 1; i < path.size(); i++) {
        int next = path[i];
        while (!active.empty() && !hasEdge(active.back(), next)) {
            if (hasUnvisitedNeighbour(active.back())) return false;  // backtracked too early
            active.pop_back();
        }
        if (active.empty()) return false;
        active.push_back(next);
        visited.insert(next);
    }
    return true;
}

// From 3, DFS must go on to 1 (still unvisited) before backtracking to 2.
//   0 -> 1, 0 -> 2, 0 -> 3, 3 -> 1
TEST(DepthFirstSearch, GoesDeepBeforeWide) {
    std::vector<std::pair<int, int>> edges = {{0, 1}, {0, 2}, {0, 3}, {3, 1}};
    Graph<int> graph;
    for (const auto &[from, to] : edges) graph.addEdge(from, to);
    const auto path = dfsFrom(graph, 0);
    ASSERT_EQ(path.size(), 4u);
    EXPECT_TRUE(isDepthFirstOrder(edges, path)) << "path: " << testing::PrintToString(path);
}
