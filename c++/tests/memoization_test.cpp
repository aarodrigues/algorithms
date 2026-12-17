#include "test_helpers.hpp"
#include "algorithms/Memoization/memoization.hpp"

TEST(Memoization, FibonacciSmallValues) {
    Memoization memo;
    const long expected[] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
    for (int n = 0; n <= 10; n++) EXPECT_EQ(memo.fibonacci(n), expected[n]) << "n=" << n;
}

TEST(Memoization, FibonacciLargeValue) {
    Memoization memo;
    EXPECT_EQ(memo.fibonacci(50), 12586269025L);
}

TEST(Memoization, Factorial) {
    Memoization memo;
    EXPECT_EQ(memo.factorial(0), 1);
    EXPECT_EQ(memo.factorial(1), 1);
    EXPECT_EQ(memo.factorial(5), 120);
    EXPECT_EQ(memo.factorial(10), 3628800);
    EXPECT_EQ(memo.factorial(20), 2432902008176640000L);
}
