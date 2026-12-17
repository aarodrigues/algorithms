import pytest

from loader import load

binarysearchtree = load("data_structures/BinarySearchTree/binarysearchtree.py")

KEYS = [50, 30, 70, 20, 40, 60, 80]


@pytest.fixture
def tree():
    t = binarysearchtree.BinarySearchTree()
    for key in KEYS:
        t.insert(key)
    return t


def in_order(tree, capsys):
    capsys.readouterr()
    tree.printInOrder()
    return [int(line) for line in capsys.readouterr().out.split()]


def test_prints_in_order(tree, capsys):
    assert in_order(tree, capsys) == sorted(KEYS)


def test_size_counts_items(tree):
    assert tree.size == len(KEYS)


def test_duplicate_insert_does_not_grow(tree):
    tree.insert(50)
    assert tree.size == len(KEYS)


@pytest.mark.parametrize("key", [20, 30, 50], ids=["leaf", "two-children", "root"])
def test_delete(tree, capsys, key):
    tree.delete(key)
    assert tree.size == len(KEYS) - 1
    assert in_order(tree, capsys) == sorted(k for k in KEYS if k != key)


def test_delete_missing_key(tree):
    tree.delete(999)
    assert tree.size == len(KEYS)


def test_print_empty_tree(capsys):
    binarysearchtree.BinarySearchTree().printInOrder()
    assert capsys.readouterr().out == ""
