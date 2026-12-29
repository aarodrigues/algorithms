#include <iostream>
#include "avltree.hpp"

int main()
{
    std::cout << "Hello AVL Tree!\n";

    // Keys equal values here, so every print shows the keys.
    AVLTree tree;

    /* Sorted inserts would turn a plain binary search tree into a list.
       The AVL tree rotates as it goes and ends up perfectly balanced:

                4
              /   \
             2     6
            / \   / \
           1   3 5   7
    */
    for (int key = 1; key <= 7; key++) {
        tree.insert(key, key);
    }

    std::cout << "\nAfter inserting 1 to 7 in order\n";
    std::cout << "In-order (always sorted):\n";
    tree.print(PrintOrder::IN_ORDER);
    std::cout << "Pre-order (shows the shape, root first):\n";
    tree.print(PrintOrder::PRE_ORDER);
    std::cout << "Post-order (root last):\n";
    tree.print(PrintOrder::POST_ORDER);

    // Lookups.
    std::cout << "\nContains 5? " << (tree.contains(5) ? "yes" : "no") << '\n';
    std::cout << "Contains 9? " << (tree.contains(9) ? "yes" : "no") << '\n';

    /* Removing 5, 6 and 7 empties the right side, so the tree rotates again:

                4                2
              /                 / \
             2         ->      1   4
            / \                   /
           1   3                 3
    */
    for (int key : {5, 6, 7}) {
        tree.remove(key);
    }
    std::cout << "\nAfter removing 5, 6 and 7\n";
    std::cout << "Pre-order:\n";
    tree.print(PrintOrder::PRE_ORDER);
    std::cout << "Remove 42 (not in the tree)? " << (tree.remove(42) ? "removed" : "not found") << '\n';

    // Keys and values can differ: find returns a pointer to the value,
    // or nullptr when the key is missing.
    AVLTree ages;
    ages.insert(1, 30);
    ages.insert(2, 25);
    ages.insert(2, 26);  // same key again: the value is overwritten

    std::cout << "\nValue for key 2: ";
    if (int *age = ages.find(2)) {
        std::cout << *age << '\n';
    }
    std::cout << "Value for key 3: " << (ages.find(3) ? "found" : "not found") << '\n';

    return 0;
}
