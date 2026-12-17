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


def test_dfs_goes_deep_before_wide():
    #   0 -> 1 -> 3
    #   0 -> 2
    graph = build(dfs, [(0, 1), (0, 2), (1, 3)])
    graph.deepFirstSearch(0)
    path = graph.path
    first, second = (1, 2) if path.index(1) < path.index(2) else (2, 1)
    if first == 1:
        assert path.index(3) < path.index(2), "visited 1 but went to 2 before 1's child 3"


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
