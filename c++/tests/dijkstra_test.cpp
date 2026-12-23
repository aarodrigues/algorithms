#include <map>
#include <string>

#include "test_helpers.hpp"
#include "dijkstra.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;

// dijkstra() only prints the distances, so the test parses its output:
// "<vertex> is located at distance of <distance>".
template <typename T>
std::map<std::string, int> distancesFrom(Graph<T> &graph, const T &start) {
    std::map<std::string, int> result;
    const std::string separator = " is located at distance of ";
    for (const auto &line : lines(captureStdout([&] { graph.dijkstra(start); }))) {
        auto at = line.find(separator);
        if (at == std::string::npos) continue;
        result[line.substr(0, at)] = std::stoi(line.substr(at + separator.size()));
    }
    return result;
}

TEST(Dijkstra, PrefersCheaperIndirectPath) {
    Graph<std::string> graph(3);
    graph.addEdge("Salvador", "Feira de Santana", 3);
    graph.addEdge("Salvador", "Camacari", 1);
    graph.addEdge("Camacari", "Feira de Santana", 1);
    auto distances = distancesFrom(graph, std::string("Salvador"));
    EXPECT_EQ(distances["Salvador"], 0);
    EXPECT_EQ(distances["Camacari"], 1);
    EXPECT_EQ(distances["Feira de Santana"], 2);
}

TEST(Dijkstra, ClassicExample) {
    Graph<int> graph(6);
    graph.addEdge(0, 1, 7);
    graph.addEdge(0, 2, 9);
    graph.addEdge(0, 5, 14);
    graph.addEdge(1, 2, 10);
    graph.addEdge(1, 3, 15);
    graph.addEdge(2, 3, 11);
    graph.addEdge(2, 5, 2);
    graph.addEdge(3, 4, 6);
    graph.addEdge(4, 5, 9);
    auto distances = distancesFrom(graph, 0);
    EXPECT_EQ(distances, (std::map<std::string, int>{
                             {"0", 0}, {"1", 7}, {"2", 9}, {"3", 20}, {"4", 20}, {"5", 11}}));
}

TEST(Dijkstra, LargeWeightsAreNotCappedByInfinity) {
    Graph<int> graph(2);
    graph.addEdge(0, 1, 100000);
    auto distances = distancesFrom(graph, 0);
    EXPECT_EQ(distances["1"], 100000);
}

// One-way edges: 0 -> 1 -> 2 -> 0. From 1, reaching 0 means going through 2.
TEST(Dijkstra, DirectedGraph) {
    Graph<int> graph(3, false);
    graph.addEdge(0, 1, 5);
    graph.addEdge(1, 2, 5);
    graph.addEdge(2, 0, 1);
    auto distances = distancesFrom(graph, 1);
    EXPECT_EQ(distances["1"], 0);
    EXPECT_EQ(distances["2"], 5);
    EXPECT_EQ(distances["0"], 6);  // 1 -> 2 -> 0, not the reverse of 0 -> 1
}

// One-way edges into vertex 2, which has no outgoing edges (a sink).
// Its distance must still be computed: 0 -> 1 -> 2 costs 2 + 3.
TEST(Dijkstra, DirectedGraphWithSinkVertex) {
    Graph<int> graph(3, false);
    graph.addEdge(0, 1, 2);
    graph.addEdge(1, 2, 3);
    graph.addEdge(0, 2, 10);
    auto distances = distancesFrom(graph, 0);
    EXPECT_EQ(distances["0"], 0);
    EXPECT_EQ(distances["1"], 2);
    EXPECT_EQ(distances["2"], 5);
}

// Vertices that can't be reached must keep the "infinite" distance: larger
// than any real path in the graph.
TEST(Dijkstra, UnreachableVerticesStayInfinite) {
    Graph<int> graph(4);
    graph.addEdge(0, 1, 1);
    graph.addEdge(2, 3, 1);  // a separate piece of the graph
    auto distances = distancesFrom(graph, 0);
    EXPECT_EQ(distances["0"], 0);
    EXPECT_EQ(distances["1"], 1);
    const int total_weight = 2;
    EXPECT_GT(distances["2"], total_weight);
    EXPECT_GT(distances["3"], total_weight);
}
