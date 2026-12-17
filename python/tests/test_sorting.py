import random

import pytest

from loader import load

bubblesort = load("algorithms/Sorting/bubblesort.py")
mergesort = load("algorithms/Sorting/mergesort.py")
quicksort = load("algorithms/Sorting/quicksort.py")

SORTERS = {
    "bubble": bubblesort.BubbleSort,
    "merge": mergesort.MergeSort,
    "quick": quicksort.QuickSort,
}


def sorting_inputs():
    inputs = [
        [],
        [42],
        [2, 1],
        [1, 2, 3, 4, 5],
        [5, 4, 3, 2, 1],
        [3, 3, 3, 3],
        [5, 1, 5, 1, 5, 1],
        [9, 8, 3, 4, 6, 5, 2, 7, 1, 10],
    ]
    rng = random.Random(12345)
    for size in (1, 2, 4, 8, 16, 32, 64):
        for _ in range(5):
            inputs.append([rng.randint(-1000, 1000) for _ in range(size)])
    return inputs


@pytest.mark.parametrize("name", SORTERS)
@pytest.mark.parametrize("values", sorting_inputs(), ids=lambda v: f"len{len(v)}")
def test_sorts_like_builtin_sorted(name, values):
    actual = list(values)
    SORTERS[name]().sort(actual)
    assert actual == sorted(values)
