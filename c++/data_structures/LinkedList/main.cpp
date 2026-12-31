#include <iostream>
#include <string>
#include <utility>
#include "linkedlist.hpp"

static void show(LinkedList<std::string> &list, const std::string &title) {
    std::cout << "\n== " << title << " (size " << list.size << ") ==\n";
    if (list.head == nullptr) {
        std::cout << "(empty)\n";  // print() shows nothing for an empty list
    } else {
        list.print();
    }
}

int main()
{
    std::cout << "Linked List demo\n";

    /*
     * add() appends at the end, so the order is kept:
     *
     *   head -> [2|two] -> [4|four] -> [6|six] -> [8|eight] -> nullptr
     */
    LinkedList<std::string> list;
    list.add(2, "two");
    list.add(4, "four");
    list.add(6, "six");
    list.add(8, "eight");
    show(list, "After adding 2, 4, 6, 8");

    // Removing the head: head now points at the second node.
    list.remove(2);
    show(list, "After removing head 2");

    // Removing from the middle: the node before it skips over it.
    list.add(10, "ten");
    list.remove(6);
    show(list, "After adding 10 and removing middle 6");

    // Removing the tail: the node before it now points at nullptr.
    list.remove(10);
    show(list, "After removing tail 10");

    // A key that is not in the list: nothing changes.
    list.remove(99);
    show(list, "After removing missing key 99");

    // Duplicate keys: remove() takes out only the first match.
    list.add(4, "four again");
    list.remove(4);
    show(list, "After adding a second 4 and removing 4 once");

    /*
     * Moving hands the nodes over without copying them:
     * the new list takes head and size, the old one is left empty.
     */
    LinkedList<std::string> moved = std::move(list);
    show(moved, "Moved-to list");
    show(list, "Moved-from list");

    // The moved-from list can still be used.
    list.add(1, "one");
    show(list, "Moved-from list after adding 1");

    // clear() deletes every node, one at a time.
    moved.clear();
    show(moved, "Moved-to list after clear()");

    return 0;
}
