#include <string>
#include <vector>

#include "test_helpers.hpp"
#include "avltree.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;

// The tests use only the public interface. A binary search tree can be
// rebuilt exactly from its pre-order listing, so comparing that listing
// checks the tree's whole shape, and with it whether rotations happened.
static std::vector<std::string> printed(AVLTree &tree, PrintOrder order) {
    return lines(captureStdout([&] { tree.print(order); }));
}

static std::vector<std::string> inOrder(AVLTree &tree) {
    return printed(tree, PrintOrder::IN_ORDER);
}

static std::vector<std::string> preOrder(AVLTree &tree) {
    return printed(tree, PrintOrder::PRE_ORDER);
}

// Keys equal values here, and none of these inserts needs a rotation:
//
//          50
//        /    \.
//      30      70
//     /  \    /  \.
//    20  40  60  80
static void insertSample(AVLTree &tree) {
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, key);
}

// ---- insert and find ----

TEST(AVLTree, ContainsInsertedKeys) {
    AVLTree tree;
    insertSample(tree);
    for (int key : {50, 30, 70, 20, 40, 60, 80}) EXPECT_TRUE(tree.contains(key)) << key;
    for (int key : {0, 35, 65, 100}) EXPECT_FALSE(tree.contains(key)) << key;
}

TEST(AVLTree, FindReturnsValueOrNull) {
    AVLTree tree;
    tree.insert(10, 100);
    tree.insert(20, 200);
    ASSERT_NE(tree.find(20), nullptr);
    EXPECT_EQ(*tree.find(20), 200);
    EXPECT_EQ(tree.find(30), nullptr);
}

TEST(AVLTree, InsertingExistingKeyOverwritesValue) {
    AVLTree tree;
    tree.insert(10, 1);
    tree.insert(10, 2);
    ASSERT_NE(tree.find(10), nullptr);
    EXPECT_EQ(*tree.find(10), 2);
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"2"}));  // still one node
}

TEST(AVLTree, EmptyTreeContainsNothing) {
    AVLTree tree;
    EXPECT_FALSE(tree.contains(1));
    EXPECT_EQ(tree.find(1), nullptr);
}

// ---- printing ----

TEST(AVLTree, PrintsInOrder) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(inOrder(tree),
              (std::vector<std::string>{"20", "30", "40", "50", "60", "70", "80"}));
}

TEST(AVLTree, PrintPreOrder) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(preOrder(tree),
              (std::vector<std::string>{"50", "30", "20", "40", "70", "60", "80"}));
}

TEST(AVLTree, PrintPostOrder) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_EQ(printed(tree, PrintOrder::POST_ORDER),
              (std::vector<std::string>{"20", "40", "30", "60", "80", "70", "50"}));
}

TEST(AVLTree, PrintEmptyTreePrintsNothing) {
    AVLTree tree;
    EXPECT_TRUE(inOrder(tree).empty());
    EXPECT_TRUE(preOrder(tree).empty());
    EXPECT_TRUE(printed(tree, PrintOrder::POST_ORDER).empty());
}

// ---- balancing on insert ----

// Inserting sorted keys into a plain BST makes a linked list. An AVL tree
// must rebalance: 7 keys fit in a perfect tree of height 3, and there is only
// one such tree:
//
//          4
//        /   \.
//       2     6
//      / \   / \.
//     1   3 5   7
TEST(AVLTree, StaysBalancedOnAscendingInserts) {
    AVLTree tree;
    for (int key = 1; key <= 7; key++) tree.insert(key, key);
    EXPECT_EQ(preOrder(tree), (std::vector<std::string>{"4", "2", "1", "3", "6", "5", "7"}));
}

TEST(AVLTree, StaysBalancedOnDescendingInserts) {
    AVLTree tree;
    for (int key = 7; key >= 1; key--) tree.insert(key, key);
    EXPECT_EQ(preOrder(tree), (std::vector<std::string>{"4", "2", "1", "3", "6", "5", "7"}));
}

// 30, 10, 20 needs a left rotation then a right one (left-right case);
// 10, 30, 20 the mirror image (right-left case). Both end with 20 on top.
TEST(AVLTree, LeftRightAndRightLeftCases) {
    AVLTree lr;
    for (int key : {30, 10, 20}) lr.insert(key, key);
    EXPECT_EQ(preOrder(lr), (std::vector<std::string>{"20", "10", "30"}));

    AVLTree rl;
    for (int key : {10, 30, 20}) rl.insert(key, key);
    EXPECT_EQ(preOrder(rl), (std::vector<std::string>{"20", "10", "30"}));
}

// ---- remove ----

TEST(AVLTree, RemoveKeyWithTwoChildren) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_TRUE(tree.remove(30));
    EXPECT_FALSE(tree.contains(30));
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20", "40", "50", "60", "70", "80"}));
}

TEST(AVLTree, RemoveRoot) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_TRUE(tree.remove(50));
    EXPECT_FALSE(tree.contains(50));
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20", "30", "40", "60", "70", "80"}));
}

TEST(AVLTree, RemoveMissingKeyReturnsFalse) {
    AVLTree tree;
    insertSample(tree);
    EXPECT_FALSE(tree.remove(999));
    EXPECT_EQ(inOrder(tree),
              (std::vector<std::string>{"20", "30", "40", "50", "60", "70", "80"}));
}

TEST(AVLTree, RemoveFromEmptyTreeReturnsFalse) {
    AVLTree tree;
    EXPECT_FALSE(tree.remove(1));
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

TEST(AVLTree, RemoveEveryKeyLeavesEmptyTree) {
    AVLTree tree;
    insertSample(tree);
    for (int key : {50, 30, 70, 20, 40, 60, 80}) EXPECT_TRUE(tree.remove(key)) << key;
    EXPECT_TRUE(inOrder(tree).empty());
    EXPECT_FALSE(tree.contains(50));
}

// ---- balancing on remove ----

// Removing 60, 70 and 80 leaves 50 with a left side 2 levels taller than its
// right, so the tree must rotate right around 50:
//
//          50                30
//         /                 /  \.
//       30        ->       20   50
//      /  \                    /
//     20  40                  40
TEST(AVLTree, StaysBalancedAfterRemove) {
    AVLTree tree;
    insertSample(tree);
    for (int key : {60, 70, 80}) EXPECT_TRUE(tree.remove(key)) << key;
    EXPECT_EQ(preOrder(tree), (std::vector<std::string>{"30", "20", "50", "40"}));
}
