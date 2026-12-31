#include "test_helpers.hpp"
#include "linkedlist.hpp"

using test_helpers::captureStdout;

static std::string printed(LinkedList<std::string> &list) {
    return captureStdout([&] { list.print(); });
}

static LinkedList<std::string> sampleList() {
    LinkedList<std::string> list;
    list.add(1, "a");
    list.add(2, "b");
    list.add(3, "c");
    return list;
}

TEST(LinkedList, AddKeepsOrder) {
    auto list = sampleList();
    EXPECT_EQ(list.size, 3);
    EXPECT_EQ(printed(list), "1 - a | 2 - b | 3 - c\n");
}

TEST(LinkedList, RemoveHead) {
    auto list = sampleList();
    list.remove(1);
    EXPECT_EQ(list.size, 2);
    EXPECT_EQ(printed(list), "2 - b | 3 - c\n");
}

TEST(LinkedList, RemoveMiddle) {
    auto list = sampleList();
    list.remove(2);
    EXPECT_EQ(list.size, 2);
    EXPECT_EQ(printed(list), "1 - a | 3 - c\n");
}

TEST(LinkedList, RemoveTail) {
    auto list = sampleList();
    list.remove(3);
    EXPECT_EQ(list.size, 2);
    EXPECT_EQ(printed(list), "1 - a | 2 - b\n");
}

TEST(LinkedList, RemoveMissingKeyKeepsSize) {
    auto list = sampleList();
    list.remove(99);
    EXPECT_EQ(list.size, 3);
}

TEST(LinkedList, RemoveFromEmptyList) {
    LinkedList<std::string> list;
    list.remove(1);
    EXPECT_EQ(list.size, 0);
}

TEST(LinkedList, PrintEmptyList) {
    LinkedList<std::string> list;
    std::string output = printed(list);
    EXPECT_TRUE(output.empty() || output == "\n") << output;
}

// Whichever nodes remove() takes out, `size` must match the nodes left.
TEST(LinkedList, SizeMatchesNodesAfterRemovingDuplicateKey) {
    LinkedList<std::string> list;
    list.add(1, "a");
    list.add(1, "b");
    list.add(2, "c");
    list.remove(1);
    int nodes = 0;
    for (auto *node = list.head.get(); node != nullptr; node = node->next.get()) nodes++;
    EXPECT_EQ(list.size, nodes);
    EXPECT_LT(nodes, 3);
}
