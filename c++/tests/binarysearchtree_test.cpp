#include <algorithm>

#include "test_helpers.hpp"
#include "binarysearchtree.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;

static std::vector<std::string> inOrder(BinarySearchTree<std::string> &tree) {
    auto output = lines(captureStdout([&] { tree.printInOrder(); }));
    output.erase(output.begin());  // "Printing In Order" header
    return output;
}

static BinarySearchTree<std::string> sampleTree() {
    BinarySearchTree<std::string> tree;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.insert(key, "v" + std::to_string(key));
    return tree;
}

TEST(BinarySearchTree, PrintsInOrder) {
    auto tree = sampleTree();
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20: v20", "30: v30", "40: v40", "50: v50",
                                                       "60: v60", "70: v70", "80: v80"}));
}

TEST(BinarySearchTree, RemoveLeaf) {
    auto tree = sampleTree();
    tree.remove(20);
    EXPECT_EQ(inOrder(tree).front(), "30: v30");
    EXPECT_EQ(inOrder(tree).size(), 6u);
}

TEST(BinarySearchTree, RemoveNodeWithTwoChildren) {
    auto tree = sampleTree();
    tree.remove(50);
    EXPECT_EQ(inOrder(tree), (std::vector<std::string>{"20: v20", "30: v30", "40: v40", "60: v60",
                                                       "70: v70", "80: v80"}));
}

TEST(BinarySearchTree, RemoveMissingKeyDoesNothing) {
    auto tree = sampleTree();
    tree.remove(999);
    EXPECT_EQ(inOrder(tree).size(), 7u);
}

TEST(BinarySearchTree, InsertExistingKeyAddsNoNode) {
    auto tree = sampleTree();
    tree.insert(50, "again");
    auto output = inOrder(tree);
    EXPECT_EQ(output.size(), 7u);
    EXPECT_EQ(std::count_if(output.begin(), output.end(),
                            [](const std::string &line) { return line.rfind("50:", 0) == 0; }),
              1);
}

TEST(BinarySearchTree, PrintEmptyTree) {
    BinarySearchTree<std::string> tree;
    EXPECT_TRUE(inOrder(tree).empty());
}

TEST(BinarySearchTree, EmptyTreeHasSizeZero) {
    BinarySearchTree<std::string> tree;
    EXPECT_EQ(tree.size(), 0);
}

TEST(BinarySearchTree, SizeCountsEachInsertOnce) {
    BinarySearchTree<std::string> tree;
    int expected = 0;
    for (int key : {50, 30, 70, 20, 40, 60, 80}) {
        tree.insert(key, "v");
        EXPECT_EQ(tree.size(), ++expected) << "after inserting " << key;
    }
}

TEST(BinarySearchTree, SizeCountsInsertsIntoDeepTree) {
    // Ascending keys make a chain: each insert goes through every node above it.
    BinarySearchTree<std::string> tree;
    for (int key = 1; key <= 10; ++key) tree.insert(key, "v");
    EXPECT_EQ(tree.size(), 10);
}

TEST(BinarySearchTree, SizeUnchangedWhenInsertingExistingKey) {
    auto tree = sampleTree();
    tree.insert(50, "again");
    tree.insert(20, "again");
    EXPECT_EQ(tree.size(), 7);
}

TEST(BinarySearchTree, SizeAfterRemovingLeaf) {
    auto tree = sampleTree();
    tree.remove(20);
    EXPECT_EQ(tree.size(), 6);
}

TEST(BinarySearchTree, SizeAfterRemovingNodeWithOneChild) {
    auto tree = sampleTree();
    tree.remove(20);  // now 30 has only the right child 40
    tree.remove(30);
    EXPECT_EQ(tree.size(), 5);
}

TEST(BinarySearchTree, SizeAfterRemovingNodeWithTwoChildren) {
    // The successor is removed by a recursive call: it must be counted once.
    auto tree = sampleTree();
    tree.remove(50);
    EXPECT_EQ(tree.size(), 6);
}

TEST(BinarySearchTree, SizeUnchangedWhenRemovingMissingKey) {
    auto tree = sampleTree();
    tree.remove(999);
    EXPECT_EQ(tree.size(), 7);
}

TEST(BinarySearchTree, SizeZeroAfterRemovingEveryKey) {
    auto tree = sampleTree();
    for (int key : {50, 30, 70, 20, 40, 60, 80}) tree.remove(key);
    EXPECT_EQ(tree.size(), 0);
    tree.remove(50);  // removing from an empty tree
    EXPECT_EQ(tree.size(), 0);
}

TEST(BinarySearchTree, SizeMatchesPrintedNodes) {
    auto tree = sampleTree();
    tree.remove(50);
    tree.remove(20);
    tree.insert(55, "v55");
    tree.insert(60, "again");
    EXPECT_EQ(static_cast<std::size_t>(tree.size()), inOrder(tree).size());
}
