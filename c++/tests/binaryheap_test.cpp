#include <algorithm>
#include <cstdlib>
#include <functional>
#include <stdexcept>
#include <vector>

#include "test_helpers.hpp"
#include "binaryHeap.hpp"

using test_helpers::captureStdout;
using test_helpers::lines;
using test_helpers::randomVector;

using MinHeap = BinaryHeap<std::less<int>>;
using MaxHeap = BinaryHeap<std::greater<int>>;

// Extracts `count` items, in the order the heap gives them.
template<typename Heap>
static std::vector<int> extractAll(Heap &heap, int count) {
    std::vector<int> extracted;
    for (int i = 0; i < count; i++) extracted.push_back(heap.extract());
    return extracted;
}

TEST(BinaryHeap, MinHeapExtractsInAscendingOrder) {
    std::mt19937 rng(7);
    for (int size : {1, 2, 5, 10, 11, 50, 1000}) {  // 11+ forces a resize
        auto values = randomVector(rng, size, -100, 100);
        MinHeap heap;
        for (int v : values) heap.insert(v);
        std::sort(values.begin(), values.end());
        EXPECT_EQ(extractAll(heap, size), values) << "size " << size;
    }
}

TEST(BinaryHeap, MaxHeapExtractsInDescendingOrder) {
    std::mt19937 rng(7);
    for (int size : {1, 2, 5, 10, 11, 50, 1000}) {
        auto values = randomVector(rng, size, -100, 100);
        MaxHeap heap;
        for (int v : values) heap.insert(v);
        std::sort(values.begin(), values.end(), std::greater<int>());
        EXPECT_EQ(extractAll(heap, size), values) << "size " << size;
    }
}

TEST(BinaryHeap, ThrowsWhenEmpty) {
    MinHeap min;
    MaxHeap max;
    EXPECT_THROW(min.extract(), std::out_of_range);
    EXPECT_THROW(max.extract(), std::out_of_range);
}

TEST(BinaryHeap, ThrowsAfterBeingEmptied) {
    MinHeap heap;
    heap.insert(1);
    heap.insert(2);
    heap.extract();
    heap.extract();
    EXPECT_THROW(heap.extract(), std::out_of_range);
}

TEST(BinaryHeap, SingleItem) {
    MaxHeap heap;
    heap.insert(42);
    EXPECT_EQ(heap.extract(), 42);
}

TEST(BinaryHeap, KeepsDuplicates) {
    MinHeap heap;
    for (int v : {5, 1, 5, 1, 5, 1}) heap.insert(v);
    EXPECT_EQ(extractAll(heap, 6), (std::vector<int>{1, 1, 1, 5, 5, 5}));
}

TEST(BinaryHeap, AlreadySortedAndReversedInput) {
    MinHeap ascending, descending;
    for (int v = 1; v <= 20; v++) ascending.insert(v);
    for (int v = 20; v >= 1; v--) descending.insert(v);
    std::vector<int> expected;
    for (int v = 1; v <= 20; v++) expected.push_back(v);
    EXPECT_EQ(extractAll(ascending, 20), expected);
    EXPECT_EQ(extractAll(descending, 20), expected);
}

TEST(BinaryHeap, InterleavedInsertAndExtract) {
    MaxHeap heap;
    heap.insert(3);
    heap.insert(9);
    EXPECT_EQ(heap.extract(), 9);
    heap.insert(1);
    heap.insert(7);
    EXPECT_EQ(heap.extract(), 7);
    heap.insert(8);
    EXPECT_EQ(extractAll(heap, 3), (std::vector<int>{8, 3, 1}));
}

TEST(BinaryHeap, CanBeReusedAfterEmptied) {
    MinHeap heap;
    for (int v : {4, 2, 6}) heap.insert(v);
    extractAll(heap, 3);
    for (int v : {30, 10, 20}) heap.insert(v);
    EXPECT_EQ(extractAll(heap, 3), (std::vector<int>{10, 20, 30}));
}

TEST(BinaryHeap, CustomCompare) {
    // Any type with a bool operator()(int, int) works, not only std::less / std::greater.
    struct CloserToZero {
        bool operator()(int a, int b) const { return std::abs(a) < std::abs(b); }
    };
    BinaryHeap<CloserToZero> heap;
    for (int v : {-9, 4, -1, 7, 0, -5}) heap.insert(v);
    std::vector<int> distances;
    for (int v : extractAll(heap, 6)) distances.push_back(std::abs(v));
    EXPECT_EQ(distances, (std::vector<int>{0, 1, 4, 5, 7, 9}));
}

TEST(BinaryHeap, PrintShowsTheArrayLayout) {
    // Inserting 3, 1, 2: the min-heap array is [1, 3, 2], the max-heap array is [3, 1, 2].
    MinHeap min;
    MaxHeap max;
    for (int v : {3, 1, 2}) {
        min.insert(v);
        max.insert(v);
    }
    EXPECT_EQ(lines(captureStdout([&] { min.print(); })),
              (std::vector<std::string>{"Item 0: 1", "Item 1: 3", "Item 2: 2"}));
    EXPECT_EQ(lines(captureStdout([&] { max.print(); })),
              (std::vector<std::string>{"Item 0: 3", "Item 1: 1", "Item 2: 2"}));
}

TEST(BinaryHeap, PrintEmptyHeapPrintsNothing) {
    MinHeap heap;
    EXPECT_TRUE(captureStdout([&] { heap.print(); }).empty());
}
