import pytest

from loader import load

arraylist = load("data_structures/ArrayList/arraylist.py")


@pytest.fixture
def alist():
    a = arraylist.ArrayList()
    for i in range(5):
        a.add(i * 2)  # 0 2 4 6 8
    return a


def test_size(alist):
    assert alist.size() == 5


def test_get(alist):
    assert [alist.get(i) for i in range(5)] == [0, 2, 4, 6, 8]


def test_keeps_elements_across_resizes(alist):
    for i in range(5, 100):
        alist.add(i * 2)
    assert alist.size() == 100
    assert [alist.get(i) for i in range(100)] == [i * 2 for i in range(100)]


def test_remove_shifts_later_elements(alist):
    alist.remove(1)
    assert alist.size() == 4
    assert [alist.get(i) for i in range(4)] == [0, 4, 6, 8]


def test_remove_last_element_when_full():
    a = arraylist.ArrayList()
    a.add(1)
    a.add(2)  # exactly at capacity
    a.remove(1)
    assert a.size() == 1
    assert a.get(0) == 1


@pytest.mark.parametrize("index", [5, 100, -6])
def test_get_out_of_range_raises(alist, index):
    with pytest.raises(IndexError):
        alist.get(index)
