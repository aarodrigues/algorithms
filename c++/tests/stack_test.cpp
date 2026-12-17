#include "test_helpers.hpp"
#include "stack.hpp"

TEST(Stack, LastInFirstOut) {
    Stack<int> stack;
    for (int i = 1; i <= 5; i++) stack.put(i);
    EXPECT_EQ(stack.lengh(), 5);
    for (int i = 5; i >= 1; i--) EXPECT_EQ(stack.pop(), i);
    EXPECT_EQ(stack.lengh(), 0);
}

TEST(Stack, ReuseAfterEmptying) {
    Stack<int> stack;
    stack.put(1);
    EXPECT_EQ(stack.pop(), 1);
    stack.put(2);
    EXPECT_EQ(stack.pop(), 2);
}

TEST(Stack, PrintEmptyStack) {
    Stack<int> stack;
    EXPECT_NO_FATAL_FAILURE(test_helpers::captureStdout([&] { stack.print(); }));
}

TEST(Stack, ThrowsWhenEmpty) {
    Stack<int> stack;
    EXPECT_ANY_THROW(stack.pop());
}

TEST(Stack, PrintShowsItemsFromTopToBottom) {
    Stack<int> stack;
    for (int i = 1; i <= 3; i++) stack.put(i);
    EXPECT_EQ(test_helpers::captureStdout([&] { stack.print(); }), "3 2 1\n");
}
