#include "test_helpers.hpp"
#include "data_structures/AVLTree/avltree.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;

static std::vector<std::string> inOrder(AVLTree &tree) {
    return lines(captureStdout([&] { tree.print(); }));
}

TEST(AVLTree, ContainsInsertedKeys) {
    AVLTree tree;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, key);
    for (int key : {50, 30, 70, 20, 40, 60, 80}) EXPECT_TRUE(tree.contains(key)) << key;
    for (int key : {0, 35, 65, 100}) EXPECT_FALSE(tree.contains(key)) << key;
}

TEST(AVLTree, PrintsInOrder) {
    AVLTree tree;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, key);
    EXPECT_EQ(inOrder(tree),
              (std::vector<std::string>{"20", "30", "40", "50", "60", "70", "80"}));
}

// Inserting sorted keys into a plain BST makes a linked list of height n.
// An AVL tree must rebalance: 7 keys fit in height 3.
TEST(AVLTree, StaysBalancedOnAscendingInserts) {
    AVLTree tree;
    for (int key = 1; key <= 7; key++) tree.insert(key, key);
    ASSERT_NE(tree.root, nullptr);
    EXPECT_EQ(tree.root->height, 3);
    EXPECT_EQ(tree.root->key, 4);
}

TEST(AVLTree, StaysBalancedOnDescendingInserts) {
    AVLTree tree;
    for (int key = 7; key >= 1; key--) tree.insert(key, key);
    ASSERT_NE(tree.root, nullptr);
    EXPECT_EQ(tree.root->height, 3);
    EXPECT_EQ(tree.root->key, 4);
}

TEST(AVLTree, LeftRightAndRightLeftCases) {
    AVLTree lr;
    for (int key : {30, 10, 20}) lr.insert(key, key);
    EXPECT_EQ(lr.root->key, 20);
    EXPECT_EQ(inOrder(lr), (std::vector<std::string>{"10", "20", "30"}));

    AVLTree rl;
    for (int key : {10, 30, 20}) rl.insert(key, key);
    EXPECT_EQ(rl.root->key, 20);
    EXPECT_EQ(inOrder(rl), (std::vector<std::string>{"10", "20", "30"}));
}

TEST(AVLTree, RemoveKey) {
    AVLTree tree;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, key);
    EXPECT_TRUE(tree.remove(30));
    EXPECT_FALSE(tree.contains(30));
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20", "40", "50", "60", "70", "80"}));
    EXPECT_FALSE(tree.remove(999));
}
