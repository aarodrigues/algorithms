#include <cmath>
#include <cstdlib>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>

#include "test_helpers.hpp"
#include "astar.hpp"

// These tests describe the A* interface in astar.hpp:
//
//   Point = std::pair<int, int>           (x, y) as (first, second)
//   Graph<Point> graph;                   or Graph<Point>(Direction::Directed)
//   graph.addEdge(from, to, weight);
//   std::map<Point, int> d = graph.aStar(start, goal, heuristic);
//
// heuristic(a, b) estimates the cost from a to b. These tests pass the
// Manhattan distance.
// It only gives the shortest path if it never overestimates, so every edge
// below weighs at least the Manhattan distance between its two points.
//
// aStar may stop as soon as it reaches the goal, so only the goal's distance
// is checked. An unreachable goal keeps the distance Graph<Point>::inf.

// Board coordinates: first is x (the column), second is y (the row).
using Point = std::pair<int, int>;

namespace {

// Manhattan distance: the right estimate for vertical and horizontal moves.
int manhattan(const Point &a, const Point &b) {
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}

int distanceToGoal(Graph<Point> &graph, const Point &start, const Point &goal) {
    return graph.aStar(start, goal, manhattan).at(goal);
}

}  // namespace

TEST(AStar, StartEqualsGoal) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{0, 0}), 0);
}

TEST(AStar, StraightLine) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    graph.addEdge(Point{1, 0}, Point{2, 0}, 1);
    graph.addEdge(Point{2, 0}, Point{3, 0}, 1);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{3, 0}), 3);
}

// The direct edge costs 5; going round through (1,1) costs 2 + 2.
TEST(AStar, PrefersCheaperIndirectPath) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{2, 0}, 5);
    graph.addEdge(Point{0, 0}, Point{1, 1}, 2);
    graph.addEdge(Point{1, 1}, Point{2, 0}, 2);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{2, 0}), 4);
}

// A common bug is to stop as soon as the goal is *discovered* (pushed onto the
// queue). The goal is first found here over the direct edge, cost 10. The real
// shortest route, through (1,0), costs 2 and is found later. A* may only stop
// when the goal is *taken off* the queue.
TEST(AStar, DoesNotStopWhenGoalIsFirstDiscovered) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{2, 0}, 10);
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    graph.addEdge(Point{1, 0}, Point{2, 0}, 1);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{2, 0}), 2);
}

// 4x4 grid with unit weights between neighbouring cells. '#' cells are walls,
// x is the column and y the row:
//
//   S # . G
//   . # . .
//   . # . .
//   . . . .
//
// The shortest way round the wall is 9 steps.
TEST(AStar, GridWithWall) {
    constexpr int size = 4;
    const std::set<std::pair<int, int>> walls = {{1, 0}, {1, 1}, {1, 2}};
    auto open = [&](int x, int y) { return x < size && y < size && !walls.contains({x, y}); };

    Graph<Point> graph;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (!open(x, y)) continue;
            if (open(x + 1, y)) graph.addEdge(Point{x, y}, Point{x + 1, y}, 1);
            if (open(x, y + 1)) graph.addEdge(Point{x, y}, Point{x, y + 1}, 1);
        }
    }
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{3, 0}), 9);
}

// One-way edges: (0,0) -> (1,0) -> (1,1) -> (0,0). From (1,0), reaching (0,0)
// means going through (1,1): 1 + 2, not the reverse of (0,0) -> (1,0).
TEST(AStar, DirectedGraph) {
    Graph<Point> graph(Direction::Directed);
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    graph.addEdge(Point{1, 0}, Point{1, 1}, 1);
    graph.addEdge(Point{1, 1}, Point{0, 0}, 2);
    EXPECT_EQ(distanceToGoal(graph, Point{1, 0}, Point{0, 0}), 3);
}

// The goal is a sink: it has edges coming in but none going out.
TEST(AStar, DirectedGraphWithSinkGoal) {
    Graph<Point> graph(Direction::Directed);
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    graph.addEdge(Point{1, 0}, Point{2, 0}, 1);
    graph.addEdge(Point{0, 0}, Point{2, 0}, 10);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{2, 0}), 2);
}

// (1,1) is a dead end with no outgoing edges, and it looks more promising
// than (1,0): f = 2 + 2 against 4 + 1. A* takes it off the queue first and
// must move on without following edges it doesn't have.
TEST(AStar, DirectedGraphWithSinkOnTheWay) {
    Graph<Point> graph(Direction::Directed);
    graph.addEdge(Point{0, 0}, Point{1, 1}, 2);
    graph.addEdge(Point{0, 0}, Point{1, 0}, 4);
    graph.addEdge(Point{1, 0}, Point{2, 0}, 4);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{2, 0}), 8);
}

TEST(AStar, UnreachableGoalStaysInfinite) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    graph.addEdge(Point{5, 5}, Point{6, 5}, 1);  // a separate piece of the graph
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{6, 5}), Graph<Point>::inf);
}

// (1,0) can be reached from (0,0), but not the other way round.
TEST(AStar, DirectedEdgeCannotBeWalkedBackwards) {
    Graph<Point> graph(Direction::Directed);
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    EXPECT_EQ(distanceToGoal(graph, Point{1, 0}, Point{0, 0}), Graph<Point>::inf);
}

TEST(AStar, LargeWeightsAreNotCappedByInfinity) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 100000);
    graph.addEdge(Point{1, 0}, Point{2, 0}, 100000);
    EXPECT_EQ(distanceToGoal(graph, Point{0, 0}, Point{2, 0}), 200000);
}

// A start the graph has never seen: nothing can be reached, and it must not
// crash looking up the start's edges.
TEST(AStar, StartNotInGraph) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    EXPECT_EQ(distanceToGoal(graph, Point{9, 9}, Point{1, 0}), Graph<Point>::inf);
}

// Points joined by straight roads, each as long as it really is, so moves go
// in any direction and the estimate is the straight line. The diagonal chain
// (0,0) -> (1,1) -> (2,2) -> (3,3) costs 3 * sqrt(2), about 4.243, and beats
// the direct road of 5. Manhattan distance would overestimate the diagonal
// and pick the 5.
TEST(AStar, DoubleWeightsWithStraightLineHeuristic) {
    auto straightLine = [](const Point &a, const Point &b) {
        return std::hypot(a.first - b.first, a.second - b.second);
    };
    Graph<Point, double> plane;
    plane.addEdge(Point{0, 0}, Point{1, 1}, straightLine(Point{0, 0}, Point{1, 1}));
    plane.addEdge(Point{1, 1}, Point{2, 2}, straightLine(Point{1, 1}, Point{2, 2}));
    plane.addEdge(Point{2, 2}, Point{3, 3}, straightLine(Point{2, 2}, Point{3, 3}));
    plane.addEdge(Point{0, 0}, Point{3, 3}, 5.0);
    const auto distances = plane.aStar(Point{0, 0}, Point{3, 3}, straightLine);
    EXPECT_NEAR(distances.at(Point{3, 3}), 3 * std::sqrt(2.0), 1e-9);
}

// With double weights, "infinite" is a real infinity.
TEST(AStar, UnreachableGoalIsInfinityForDoubleWeights) {
    auto zero = [](const Point &, const Point &) { return 0.0; };
    Graph<Point, double> plane;
    plane.addEdge(Point{0, 0}, Point{1, 0}, 1.0);
    plane.addEdge(Point{5, 5}, Point{6, 5}, 1.0);
    const auto distances = plane.aStar(Point{0, 0}, Point{6, 5}, zero);
    EXPECT_TRUE(std::isinf(distances.at(Point{6, 5})));
}

// Vertices don't have to be points: the heuristic is whatever the caller
// passes. Here an estimate table for cities, never more than the real cost.
TEST(AStar, StringVerticesWithEstimateTable) {
    Graph<std::string> roads;
    roads.addEdge("Salvador", "Feira de Santana", 3);
    roads.addEdge("Salvador", "Camacari", 1);
    roads.addEdge("Camacari", "Feira de Santana", 1);
    const std::map<std::string, int> estimate = {
        {"Salvador", 2}, {"Camacari", 1}, {"Feira de Santana", 0}};
    const auto distances = roads.aStar(
        std::string("Salvador"), std::string("Feira de Santana"),
        [&](const std::string &city, const std::string &) { return estimate.at(city); });
    EXPECT_EQ(distances.at("Feira de Santana"), 2);
}

// A heuristic of 0 gives no hint, so A* must find what Dijkstra finds.
TEST(AStar, ZeroHeuristicMatchesDijkstra) {
    Graph<int> graph;
    graph.addEdge(0, 1, 7);
    graph.addEdge(0, 2, 9);
    graph.addEdge(0, 5, 14);
    graph.addEdge(1, 2, 10);
    graph.addEdge(1, 3, 15);
    graph.addEdge(2, 3, 11);
    graph.addEdge(2, 5, 2);
    graph.addEdge(3, 4, 6);
    graph.addEdge(4, 5, 9);
    const auto distances = graph.aStar(0, 4, [](int, int) { return 0; });
    EXPECT_EQ(distances.at(4), 20);  // 0 -> 2 -> 5 -> 4
}

TEST(AStar, PrintAdjacenciesShowsPointsAsPairs) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    std::ostringstream out;
    graph.printAdjacencies(out);
    EXPECT_EQ(out.str(),
              "vertex: (0,0)->((1,0),1)\n"
              "vertex: (1,0)->((0,0),1)\n");
}

TEST(AStar, PrintDistancesOneVertexPerLine) {
    Graph<Point> graph;
    graph.addEdge(Point{0, 0}, Point{1, 0}, 1);
    std::ostringstream out;
    Graph<Point>::printDistances(graph.aStar(Point{0, 0}, Point{1, 0}, manhattan), out);
    EXPECT_EQ(out.str(),
              "((0,0),0)\n"
              "((1,0),1)\n");
}

TEST(AStar, PrintAdjacenciesWithStringVertices) {
    Graph<std::string> roads;
    roads.addEdge("Salvador", "Camacari", 1);
    std::ostringstream out;
    roads.printAdjacencies(out);
    EXPECT_EQ(out.str(),
              "vertex: Camacari->(Salvador,1)\n"
              "vertex: Salvador->(Camacari,1)\n");
}
