#include <iostream>
#include <string>
#include "binarysearchtree.hpp"

static void show(BinarySearchTree<std::string> &bst, const std::string &title) {
    std::cout << "\n== " << title << " (size " << bst.size() << ") ==\n";
    bst.printInOrder();
}

int main()
{
    std::cout << "Binary Search Tree demo\n";

    /*
     * Keys are inserted in this order: 50 30 70 20 40 60 80
     *
     *             50
     *           /    \
     *         30      70
     *        /  \    /  \
     *      20   40  60   80
     */
    BinarySearchTree<std::string> bst;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) {
        bst.insert(key, "item " + std::to_string(key));
    }
    show(bst, "After inserting 7 keys: in-order prints keys sorted");

    // Same key again: the value is replaced, no new node is added.
    bst.insert(40, "item 40 (updated)");
    show(bst, "After inserting key 40 again");

    // Case one: 20 is a leaf, it is simply removed.
    bst.remove(20);
    show(bst, "After removing leaf 20");

    // Case two: 30 now has only one child (40), which takes its place.
    bst.remove(30);
    show(bst, "After removing 30 (one child)");

    /*
     * Case three: 50 has two children. It takes the key and value of
     * the smallest key on its right (60), then 60 is removed from there.
     *
     *         60
     *       /    \
     *     40      70
     *               \
     *                80
     */
    bst.remove(50);
    show(bst, "After removing root 50 (two children)");

    // A key that is not in the tree: nothing changes.
    bst.remove(999);
    show(bst, "After removing missing key 999");

    for (int key : {40, 60, 70, 80}) {
        bst.remove(key);
    }
    show(bst, "After removing every key");

    return 0;
}
