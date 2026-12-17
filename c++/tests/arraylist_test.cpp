#include "test_helpers.hpp"
#include "arraylist.hpp"

class ArrayListTest : public ::testing::Test {
  protected:
    void SetUp() override {
        for (int i = 0; i < 5; i++) alist.add(i * 2);  // 0 2 4 6 8
    }
    ArrayList<int> alist;
};

TEST_F(ArrayListTest, AmountOfElements) { EXPECT_EQ(alist.size(), 5); }

TEST_F(ArrayListTest, GetElementByIndex) {
    alist.add(7);
    EXPECT_EQ(alist.get(5), 7);
}

TEST_F(ArrayListTest, KeepsElementsAcrossResizes) {
    for (int i = 5; i < 100; i++) alist.add(i * 2);
    ASSERT_EQ(alist.size(), 100);
    for (int i = 0; i < 100; i++) EXPECT_EQ(alist.get(i), i * 2);
}

TEST_F(ArrayListTest, RemoveShiftsLaterElements) {
    alist.remove(1);  // 0 4 6 8
    ASSERT_EQ(alist.size(), 4);
    EXPECT_EQ(alist.get(0), 0);
    EXPECT_EQ(alist.get(1), 4);
    EXPECT_EQ(alist.get(3), 8);
}

TEST_F(ArrayListTest, RemoveLastElementWhenFull) {
    ArrayList<int> full;
    full.add(1);
    full.add(2);  // exactly at capacity
    full.remove(1);
    EXPECT_EQ(full.size(), 1);
    EXPECT_EQ(full.get(0), 1);
}

TEST_F(ArrayListTest, ClearAllElements) {
    alist.clear();
    EXPECT_EQ(alist.size(), 0);
    alist.add(42);
    EXPECT_EQ(alist.get(0), 42);
}

TEST_F(ArrayListTest, GetOutOfRangeThrows) {
    EXPECT_ANY_THROW(alist.get(5));
    EXPECT_ANY_THROW(alist.get(100));
    EXPECT_ANY_THROW(alist.get(-1));
}

TEST_F(ArrayListTest, RemoveOutOfRangeThrows) {
    EXPECT_ANY_THROW(alist.remove(5));
    EXPECT_ANY_THROW(alist.remove(-1));
    EXPECT_EQ(alist.size(), 5);
}
