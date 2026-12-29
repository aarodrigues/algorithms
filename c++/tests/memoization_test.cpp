#include "test_helpers.hpp"
#include "memoization.hpp"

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

// The largest inputs whose answers still fit in a long long.
TEST(Memoization, LargestValuesThatFit) {
    Memoization memo;
    EXPECT_EQ(memo.fibonacci(92), 7540113804746346429LL);
    EXPECT_EQ(memo.factorial(20), 2432902008176640000LL);
}

// One past those limits the answer would overflow, so it must be refused.
TEST(Memoization, RejectsInputsThatWouldOverflow) {
    Memoization memo;
    EXPECT_THROW(memo.fibonacci(93), std::invalid_argument);
    EXPECT_THROW(memo.factorial(21), std::invalid_argument);
}

TEST(Memoization, FactorialRejectsNegativeInput) {
    Memoization memo;
    EXPECT_THROW(memo.factorial(-1), std::invalid_argument);
}

// fibonacci and factorial must not share a cache: after fibonacci(5) has
// stored 5, factorial(5) must still be 120, and the other way round.
TEST(Memoization, FibonacciAndFactorialKeepSeparateCaches) {
    Memoization memo;
    EXPECT_EQ(memo.fibonacci(5), 5);
    EXPECT_EQ(memo.factorial(5), 120);
    EXPECT_EQ(memo.fibonacci(5), 5);
    EXPECT_EQ(memo.factorial(6), 720);
    EXPECT_EQ(memo.fibonacci(6), 8);
}

// Asking again, or asking for a smaller value after a larger one, reads the
// cache and must give the same answers.
TEST(Memoization, RepeatedCallsGiveSameResult) {
    Memoization memo;
    EXPECT_EQ(memo.fibonacci(40), 102334155);
    EXPECT_EQ(memo.fibonacci(40), 102334155);
    EXPECT_EQ(memo.fibonacci(10), 55);
    EXPECT_EQ(memo.factorial(15), 1307674368000LL);
    EXPECT_EQ(memo.factorial(15), 1307674368000LL);
    EXPECT_EQ(memo.factorial(3), 6);
}
