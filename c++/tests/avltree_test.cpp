#include <algorithm>
#include <cstdlib>

#include "test_helpers.hpp"
#include "avltree.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;

static std::vector<std::string> inOrder(AVLTree &tree) {
    return lines(captureStdout([&] { tree.print(); }));
}

// Checks the AVL rule at every node: the heights of the left and right
// subtrees differ by at most 1. Returns the subtree height, or -1 if the
// rule is broken somewhere below.
static int checkedHeight(const AVLTree::Node *node) {
    if (node == nullptr) return 0;
    int left = checkedHeight(node->left);
    int right = checkedHeight(node->right);
    if (left < 0 || right < 0 || std::abs(left - right) > 1) return -1;
    return std::max(left, right) + 1;
}

// Keys equal values here, and none of these inserts needs a rotation:
//         50
//       /    \
//     30      70
//    /  \    /  \
//   20  40  60   80
static void insertSample(AVLTree &tree) {
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, key);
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

TEST(AVLTree, PrintPreOrder) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(lines(captureStdout([&] { tree.printPreOrder(*tree.root); })),
              (std::vector<std::string>{"50", "30", "20", "40", "70", "60", "80"}));
}

TEST(AVLTree, PrintPostOrder) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(lines(captureStdout([&] { tree.printPosOrder(*tree.root); })),
              (std::vector<std::string>{"20", "40", "30", "60", "80", "70", "50"}));
}

TEST(AVLTree, GetMinReturnsSmallestKey) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(tree.getMin().key, 20);
}

TEST(AVLTree, RemoveLeaf) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_TRUE(tree.remove(20));
    EXPECT_FALSE(tree.contains(20));
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"30", "40", "50", "60", "70", "80"}));
}

TEST(AVLTree, RemoveNodeWithOneChild) {
    AVLTree tree;
    for (int key : {50, 30, 70, 20}) tree.insert(key, key);  // 30 has only a left child
    EXPECT_TRUE(tree.remove(30));
    EXPECT_FALSE(tree.contains(30));
    EXPECT_TRUE(tree.contains(20));
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20", "50", "70"}));
}

// Removing the whole right side makes the root's left side 2 levels taller,
// so the tree must rotate to stay balanced.
TEST(AVLTree, StaysBalancedAfterRemove) {
    AVLTree tree;
    insertSample(tree);
    for (int key : {60, 70, 80}) EXPECT_TRUE(tree.remove(key)) << key;
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20", "30", "40", "50"}));
    EXPECT_NE(checkedHeight(tree.root), -1) << "a node is out of balance";
}
