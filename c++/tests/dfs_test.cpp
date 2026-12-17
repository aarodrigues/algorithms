#include <algorithm>
#include <list>
#include <set>

#include "test_helpers.hpp"
#include "algorithms/DepthFirstSearch/dfs.hpp"

using test_helpers::captureStdout;

TEST(DepthFirstSearch, FollowsAChainToTheEnd) {
    Graph graph(4);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    captureStdout([&] { graph.deepFirtSearch(0); });
    EXPECT_EQ(graph.path, (std::list<int>{0, 1, 2, 3}));
}

TEST(DepthFirstSearch, VisitsEachReachableVertexOnce) {
    Graph graph(6);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 0);
    graph.addEdge(4, 5);  // unreachable from 0
    captureStdout([&] { graph.deepFirtSearch(0); });
    EXPECT_EQ(graph.path.front(), 0);
    EXPECT_EQ(graph.path.size(), 4u);
    EXPECT_EQ(std::set<int>(graph.path.begin(), graph.path.end()), (std::set<int>{0, 1, 2, 3}));
}

// A depth-first traversal goes as deep as possible before backtracking:
// starting at 0, after visiting 1 it must visit 1's child 3 before 2.
//   0 -> 1 -> 3
//   0 -> 2
TEST(DepthFirstSearch, GoesDeepBeforeWide) {
    Graph graph(4);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    captureStdout([&] { graph.deepFirtSearch(0); });
    std::vector<int> path(graph.path.begin(), graph.path.end());
    ASSERT_EQ(path.size(), 4u);
    auto pos = [&](int v) { return std::find(path.begin(), path.end(), v) - path.begin(); };
    if (pos(1) < pos(2)) {
        EXPECT_LT(pos(3), pos(2)) << "visited 1 but went to 2 before 1's child 3";
    }
}
