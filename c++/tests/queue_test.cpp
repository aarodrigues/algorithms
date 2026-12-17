#include "test_helpers.hpp"
#include "queue.hpp"

TEST(Queue, FirstInFirstOut) {
    Queue<int> queue;
    for (int i = 1; i <= 5; i++) queue.add(i);
    EXPECT_EQ(queue.lengh(), 5);
    for (int i = 1; i <= 5; i++) EXPECT_EQ(queue.get(), i);
    EXPECT_EQ(queue.lengh(), 0);
}

// After the queue is emptied, adding again must not use the deleted tail.
TEST(Queue, ReuseAfterEmptying) {
    Queue<int> queue;
    queue.add(1);
    EXPECT_EQ(queue.get(), 1);
    queue.add(2);
    queue.add(3);
    EXPECT_EQ(queue.get(), 2);
    EXPECT_EQ(queue.get(), 3);
}

TEST(Queue, PrintEmptyQueue) {
    Queue<int> queue;
    EXPECT_NO_FATAL_FAILURE(test_helpers::captureStdout([&] { queue.print(); }));
}

TEST(Queue, ThrowsWhenEmpty) {
    Queue<int> queue;
    EXPECT_ANY_THROW(queue.get());
}

TEST(Queue, PrintShowsItemsFromFrontToBack) {
    Queue<int> queue;
    for (int i = 1; i <= 3; i++) queue.add(i);
    EXPECT_EQ(test_helpers::captureStdout([&] { queue.print(); }), "1 2 3\n");
}
