#include "test_helpers.hpp"
#include "algorithms/BinarySearch/binarysearch.hpp"

TEST(BinarySearch, FindsEveryElement) {
    std::vector<int> values = {3, 4, 5, 7, 12, 14, 18, 21, 35, 38, 44, 53, 67};
    BinarySearch bs;
    for (int value : values) EXPECT_TRUE(bs.search(values, value)) << value;
}

TEST(BinarySearch, MissingElements) {
    std::vector<int> values = {3, 4, 5, 7, 12, 14, 18, 21, 35, 38, 44, 53, 67};
    BinarySearch bs;
    for (int value : {-1, 0, 6, 13, 40, 68, 1000}) EXPECT_FALSE(bs.search(values, value)) << value;
}

TEST(BinarySearch, EmptyAndSingle) {
    BinarySearch bs;
    EXPECT_FALSE(bs.search({}, 1));
    EXPECT_TRUE(bs.search({1}, 1));
    EXPECT_FALSE(bs.search({1}, 2));
}
