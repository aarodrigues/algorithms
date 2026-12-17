#include "test_helpers.hpp"
#include "data_structures/Stack/stack.hpp"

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
