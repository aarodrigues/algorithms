import pytest

from loader import load

linkedlist = load("data_structures/LinkedList/linkedlist.py")


def items(lst):
    result, current = [], lst.root
    while current is not None:
        result.append(current.item)
        current = current.next
    return result


@pytest.fixture
def lst():
    l = linkedlist.LinkedList()
    for item in (3, 5, 7):
        l.append(item)
    return l


def test_append_and_preappend(lst):
    lst.preappend(9)
    assert items(lst) == [9, 3, 5, 7]
    assert lst.size == 4


@pytest.mark.parametrize("item", [3, 5, 7], ids=["head", "middle", "tail"])
def test_remove(lst, item):
    assert lst.remove(item) == item
    assert items(lst) == [i for i in (3, 5, 7) if i != item]
    assert lst.size == 2


def test_remove_missing(lst):
    assert lst.remove(99) is None
    assert lst.size == 3


def test_remove_from_empty_list():
    assert linkedlist.LinkedList().remove(1) is None


@pytest.mark.parametrize("item", [3, 5, 7])
def test_contains(lst, item):
    assert lst.contains(item)


def test_does_not_contain(lst):
    assert not lst.contains(99)
    assert not linkedlist.LinkedList().contains(1)


def test_print(lst, capsys):
    lst.print()
    assert capsys.readouterr().out.split() == ["3", "5", "7"]


def test_print_empty_list(capsys):
    linkedlist.LinkedList().print()
    assert capsys.readouterr().out.strip() == ""
