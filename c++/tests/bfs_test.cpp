#include <list>

#include "test_helpers.hpp"
#include "algorithms/BreadthFirstSearch/bfs.hpp"

using test_helpers::captureStdout;

//   0 -> 1 -> 3 -> 4
//   0 -> 2 -> 3
TEST(BreadthFirstSearch, VisitsLevelByLevel) {
    Graph graph(5);
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 4);
    captureStdout([&] { graph.breadthFirtSearch(0); });
    EXPECT_EQ(graph.path, (std::list<int>{0, 1, 2, 3, 4}));
}

TEST(BreadthFirstSearch, SkipsUnreachableVertices) {
    Graph graph(4);
    graph.addEdge(0, 1);
    graph.addEdge(2, 3);
    captureStdout([&] { graph.breadthFirtSearch(0); });
    EXPECT_EQ(graph.path, (std::list<int>{0, 1}));
}

TEST(BreadthFirstSearch, HandlesCycles) {
    Graph graph(3);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 0);
    captureStdout([&] { graph.breadthFirtSearch(0); });
    EXPECT_EQ(graph.path, (std::list<int>{0, 1, 2}));
}
