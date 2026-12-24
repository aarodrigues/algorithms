#include <vector>

#include "test_helpers.hpp"
#include "bfs.hpp"

using test_helpers::captureStdout;

// breadthFirstSearch() also logs each step; captureStdout keeps that out of the test output.
std::vector<int> bfsFrom(Graph<int> &graph, int start) {
    std::vector<int> path;
    captureStdout([&] { path = graph.breadthFirstSearch(start); });
    return path;
}

//   0 -> 1 -> 3 -> 4
//   0 -> 2 -> 3
TEST(BreadthFirstSearch, VisitsLevelByLevel) {
    Graph<int> graph;
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    EXPECT_EQ(bfsFrom(graph, 0), (std::vector<int>{0, 1, 2, 3, 4}));
}

TEST(BreadthFirstSearch, SkipsUnreachableVertices) {
    Graph<int> graph;
    graph.addEdge(0, 1);
    graph.addEdge(2, 3);
    EXPECT_EQ(bfsFrom(graph, 0), (std::vector<int>{0, 1}));
}

TEST(BreadthFirstSearch, HandlesCycles) {
    Graph<int> graph;
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    EXPECT_EQ(bfsFrom(graph, 0), (std::vector<int>{0, 1, 2}));
}
