import random

import pytest

from loader import load

max_heap = load("data_structures/Heap/maxHeap.py")
min_heap = load("data_structures/Heap/minHeap.py")

SIZES = [1, 2, 5, 10, 11, 50]  # 11+ forces a resize


def random_values(size, seed):
    rng = random.Random(seed)
    return [rng.randint(-100, 100) for _ in range(size)]


@pytest.mark.parametrize("size", SIZES)
@pytest.mark.parametrize("seed", range(5))
def test_max_heap_extracts_in_descending_order(size, seed):
    values = random_values(size, seed)
    heap = max_heap.MaxHeap()
    for v in values:
        heap.add(v)
    assert heap.get_max() == max(values)
    assert [heap.extract_max() for _ in values] == sorted(values, reverse=True)


@pytest.mark.parametrize("size", SIZES)
@pytest.mark.parametrize("seed", range(5))
def test_min_heap_extracts_in_ascending_order(size, seed):
    values = random_values(size, seed)
    heap = min_heap.minHeap()
    for v in values:
        heap.add(v)
    assert heap.get_min() == min(values)
    assert [heap.extract_min() for _ in values] == sorted(values)


def test_empty_max_heap_raises():
    heap = max_heap.MaxHeap()
    with pytest.raises(IndexError):
        heap.get_max()
    with pytest.raises(IndexError):
        heap.extract_max()


def test_empty_min_heap_raises():
    heap = min_heap.minHeap()
    with pytest.raises(IndexError):
        heap.get_min()
    with pytest.raises(IndexError):
        heap.extract_min()
