from collections import deque

import pytest

from loader import load

astar = load("algorithms/AStar/astar.py")

MOVES = [(0, -1), (0, 1), (-1, 0), (1, 0), (-1, -1), (-1, 1), (1, -1), (1, 1)]

OPEN = [[0] * 5 for _ in range(5)]

WALL = [
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 1, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
]

# A wall with a single gap at the far end forces a long detour.
DETOUR = [
    [0, 0, 0, 0, 0, 0],
    [1, 1, 1, 1, 1, 0],
    [0, 0, 0, 0, 0, 0],
    [0, 1, 1, 1, 1, 1],
    [0, 0, 0, 0, 0, 0],
]

BLOCKED = [
    [0, 1, 0],
    [1, 1, 0],
    [0, 0, 0],
]


def shortest_length(maze, start, end):
    """Reference answer: BFS with the same 8 moves, each costing 1."""
    rows, cols = len(maze), len(maze[0])
    distance = {start: 0}
    queue = deque([start])
    while queue:
        r, c = queue.popleft()
        for dr, dc in MOVES:
            nxt = (r + dr, c + dc)
            if 0 <= nxt[0] < rows and 0 <= nxt[1] < cols and maze[nxt[0]][nxt[1]] == 0 and nxt not in distance:
                distance[nxt] = distance[(r, c)] + 1
                queue.append(nxt)
    return distance.get(end)


def assert_valid_path(maze, path, start, end):
    assert path[0] == start and path[-1] == end
    for (r1, c1), (r2, c2) in zip(path, path[1:]):
        assert max(abs(r1 - r2), abs(c1 - c2)) == 1, "steps must be to adjacent squares"
        assert maze[r2][c2] == 0, "path goes through a wall"


@pytest.mark.parametrize(
    "maze, start, end",
    [
        (OPEN, (0, 0), (4, 4)),
        (OPEN, (2, 2), (2, 2)),
        (WALL, (0, 0), (7, 6)),
        (DETOUR, (0, 0), (4, 5)),
    ],
    ids=["open", "start-is-end", "wall", "detour"],
)
def test_finds_a_shortest_path(maze, start, end):
    path = astar.astar(maze, start, end)
    assert path is not None
    assert_valid_path(maze, path, start, end)
    assert len(path) - 1 == shortest_length(maze, start, end)


def test_returns_none_when_unreachable():
    assert astar.astar(BLOCKED, (0, 0), (2, 2)) is None
