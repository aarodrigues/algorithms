import pytest

from loader import load

queue = load("data_structures/Queue/queue.py")
stack = load("data_structures/Stack/stack.py")


def test_queue_is_first_in_first_out():
    q = queue.Queue()
    for i in range(1, 6):
        q.add(i)
    assert q.size == 5
    assert [q.get() for _ in range(5)] == [1, 2, 3, 4, 5]
    assert q.size == 0


def test_queue_reuse_after_emptying():
    q = queue.Queue()
    q.add(1)
    assert q.get() == 1
    q.add(2)
    assert q.get() == 2


def test_empty_queue_get_raises():
    with pytest.raises(IndexError):
        queue.Queue().get()


def test_show_empty_queue(capsys):
    queue.Queue().show()
    assert capsys.readouterr().out == ""


def test_stack_is_last_in_first_out():
    s = stack.Stack()
    for i in range(1, 6):
        s.put(i)
    assert s.size == 5
    assert [s.pop() for _ in range(5)] == [5, 4, 3, 2, 1]
    assert s.size == 0


def test_empty_stack_pop_raises():
    with pytest.raises(IndexError):
        stack.Stack().pop()


def test_show_empty_stack(capsys):
    stack.Stack().show()
    assert capsys.readouterr().out == ""
