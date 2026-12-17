import pytest

from loader import load

hashtable = load("data_structures/HashTable/hashtable.py")


@pytest.fixture
def table():
    return hashtable.HashTable()


def test_get_returns_stored_value(table):
    table.add("C", "Denise")
    table.add("A", "Simone")
    assert table.get("C").value == "Denise"
    assert table.get("A").value == "Simone"


def test_get_missing_returns_none(table):
    table.add("C", "Denise")
    assert table.get("nope") is None


# hash(int) == int, so with 10 buckets keys 0, 10, 20, ... all collide.
def test_collisions(table):
    for key in range(0, 100, 10):
        table.add(key, f"v{key}")
    for key in range(0, 100, 10):
        assert table.get(key).value == f"v{key}"


@pytest.mark.parametrize("removed", [0, 40, 90], ids=["head", "middle", "tail"])
def test_delete_from_chain(table, removed):
    keys = list(range(0, 100, 10))
    for key in keys:
        table.add(key, f"v{key}")
    table.delete(removed)
    assert table.get(removed) is None
    assert table.itens_number == len(keys) - 1
    for key in keys:
        if key != removed:
            assert table.get(key).value == f"v{key}"


def test_adding_existing_key_updates_value(table):
    table.add("k", "old")
    table.add("k", "new")
    assert table.get("k").value == "new"
    assert table.itens_number == 1


def test_show_itens_prints_every_pair(table, capsys):
    # Keys 0, 10 and 20 share a bucket, so this also checks chains.
    for key in (0, 10, 20, 3):
        table.add(key, f"v{key}")
    capsys.readouterr()
    table.show_itens()
    printed = sorted(capsys.readouterr().out.splitlines())
    assert printed == sorted(["0 -> v0", "10 -> v10", "20 -> v20", "3 -> v3"])
