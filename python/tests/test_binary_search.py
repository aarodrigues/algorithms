import pytest

from loader import load

binarysearch = load("algorithms/BinarySearch/binarysearch.py")

VALUES = [3, 4, 5, 7, 12, 14, 18, 21, 35, 38, 44, 53, 67]


@pytest.fixture
def bs():
    return binarysearch.BinarySearch()


def recursive(bs, array, item):
    return bs.recursively_search(array, item, 0, len(array) - 1)


def iterative(bs, array, item):
    return bs.interactive_search(array, item, 0, len(array) - 1)


@pytest.mark.parametrize("search", [recursive, iterative])
def test_finds_index_of_every_element(bs, search):
    for index, value in enumerate(VALUES):
        assert search(bs, VALUES, value) == index


@pytest.mark.parametrize("search", [recursive, iterative])
@pytest.mark.parametrize("missing", [-1, 0, 6, 13, 40, 68, 1000])
def test_missing_returns_minus_one(bs, search, missing):
    assert search(bs, VALUES, missing) == -1


@pytest.mark.parametrize("search", [recursive, iterative])
def test_empty_and_single(bs, search):
    assert search(bs, [], 1) == -1
    assert search(bs, [1], 1) == 0
    assert search(bs, [1], 2) == -1


def test_search_uses_a_strategy(bs):
    assert bs.search(VALUES, 44) == 10
