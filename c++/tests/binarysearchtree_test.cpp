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
