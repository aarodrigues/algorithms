import pytest

from loader import load

bfs = load("algorithms/BreadthFirstSearch/bfs.py")
dfs = load("algorithms/DepthFirstSearch/dfs.py")


def build(module, edges):
    graph = module.Graph()
    for from_v, to_v in edges:
        graph.addEdge(from_v, to_v)
    return graph


#   0 -> 1 -> 3 -> 4
#   0 -> 2 -> 3
DIAMOND = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4)]


def test_bfs_visits_level_by_level():
    graph = build(bfs, DIAMOND)
    graph.breathFirstSearch(0)
    assert graph.path == [0, 1, 2, 3, 4]


def test_dfs_visits_each_reachable_vertex_once():
    graph = build(dfs, DIAMOND + [(3, 0)])
    graph.deepFirstSearch(0)
    assert graph.path[0] == 0
    assert sorted(graph.path) == [0, 1, 2, 3, 4]


def is_depth_first_order(edges, path):
    """True if `path` is an order a depth-first search could produce from path[0].

    DFS may pick neighbours in any order, but it may only backtrack from a
    vertex once all of that vertex's neighbours have been visited.
    """
    visited = {path[0]}
    active = [path[0]]  # the current chain from the start
    for nxt in path[1:]:
        while active and (active[-1], nxt) not in edges:
            if any(f == active[-1] and t not in visited for f, t in edges):
                return False  # backtracked too early
            active.pop()
        if not active:
            return False
        active.append(nxt)
        visited.add(nxt)
    return True


def test_dfs_goes_deep_before_wide():
    # From 3, DFS must go on to 1 (still unvisited) before backtracking to 2.
    edges = [(0, 1), (0, 2), (0, 3), (3, 1)]
    graph = build(dfs, edges)
    graph.deepFirstSearch(0)
    assert sorted(graph.path) == [0, 1, 2, 3]
    assert is_depth_first_order(edges, graph.path), graph.path


def test_bfs_skips_unreachable_vertices():
    graph = build(bfs, [(0, 1), (1, 0), (2, 3), (3, 2)])
    graph.breathFirstSearch(0)
    assert graph.path == [0, 1]


def test_bfs_handles_cycles():
    graph = build(bfs, [(0, 1), (1, 2), (2, 0)])
    graph.breathFirstSearch(0)
    assert graph.path == [0, 1, 2]


@pytest.mark.parametrize("module, method", [(bfs, "breathFirstSearch"), (dfs, "deepFirstSearch")], ids=["bfs", "dfs"])
def test_vertex_without_outgoing_edges(module, method):
    # Vertex 2 only has incoming edges, so it never appears as a key.
    graph = build(module, [(0, 1), (1, 2)])
    getattr(graph, method)(0)
    assert sorted(graph.path) == [0, 1, 2]


@pytest.mark.parametrize("module, method", [(bfs, "breathFirstSearch"), (dfs, "deepFirstSearch")], ids=["bfs", "dfs"])
def test_non_integer_vertices(module, method):
    graph = build(module, [("a", "b"), ("b", "c")])
    getattr(graph, method)("a")
    assert sorted(graph.path) == ["a", "b", "c"]


@pytest.mark.parametrize("module, method", [(bfs, "breathFirstSearch"), (dfs, "deepFirstSearch")], ids=["bfs", "dfs"])
def test_searching_twice_gives_same_path(module, method):
    graph = build(module, DIAMOND)
    getattr(graph, method)(0)
    first = list(graph.path)
    getattr(graph, method)(0)
    assert graph.path == first
