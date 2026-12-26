#include <cmath>
#include <cstdlib>
#include <iostream>
#include <utility>
#include "astar.hpp"

using Point = std::pair<int, int>;  // (x, y)

int main()
{
    std::cout << "Hello A* Algorithm!\n";

    // A 4x4 board where you move one cell up, down, left or right.
    // '#' cells are walls:
    //
    //   S # . G
    //   . # . .
    //   . # . .
    //   . . . .
    // A cell is open if it is on the board and not a wall.
    auto open = [](int x, int y) { return x < 4 && y < 4 && !(x == 1 && y < 3); };

    Graph<Point> board;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (!open(x, y)) continue;
            if (open(x + 1, y)) board.addEdge({x, y}, {x + 1, y}, 1);
            if (open(x, y + 1)) board.addEdge({x, y}, {x, y + 1}, 1);
        }
    }

    // Manhattan distance: the cost if there were no walls in the way.
    auto manhattan = [](const Point &a, const Point &b) {
        return std::abs(a.first - b.first) + std::abs(a.second - b.second);
    };

    const Point start{0, 0}, goal{3, 0};
    const auto board_distances = board.aStar(start, goal, manhattan);
    std::cout << "\nBoard: going round the wall from (0,0) to (3,0) costs "
              << board_distances.at(goal) << '\n';

    // Points in the plane joined by straight roads, each as long as it really
    // is. Moves can go in any direction, so the estimate is the straight line.
    auto straight_line = [](const Point &a, const Point &b) {
        return std::hypot(a.first - b.first, a.second - b.second);
    };

    Graph<Point, double> plane;
    plane.addEdge({0, 0}, {1, 1}, straight_line({0, 0}, {1, 1}));
    plane.addEdge({1, 1}, {2, 2}, straight_line({1, 1}, {2, 2}));
    plane.addEdge({2, 2}, {3, 3}, straight_line({2, 2}, {3, 3}));
    plane.addEdge({0, 0}, {3, 3}, 5.0);  // a slow direct road

    std::cout << "\nPlane: roads\n";
    plane.printAdjacencies();

    const auto plane_distances = plane.aStar({0, 0}, {3, 3}, straight_line);
    std::cout << "\nPlane: distances found on the way to (3,3)\n";
    plane.printDistances(plane_distances);

    return 0;
}
