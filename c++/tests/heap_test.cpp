#include <algorithm>
#include <functional>

#include "test_helpers.hpp"
#include "data_structures/BinaryHeap/maxheap.hpp"
#include "data_structures/BinaryHeap/minheap.hpp"

using test_helpers::randomVector;

TEST(MaxHeap, ExtractsInDescendingOrder) {
    std::mt19937 rng(7);
    for (int size : {1, 2, 5, 10, 11, 50}) {  // 11+ forces a resize
        auto values = randomVector(rng, size, -100, 100);
        MaxHeap heap;
        for (int v : values) heap.insert(v);
        std::vector<int> extracted;
        for (int i = 0; i < size; i++) extracted.push_back(heap.extractMax());
        std::sort(values.begin(), values.end(), std::greater<int>());
        EXPECT_EQ(extracted, values) << "size " << size;
    }
}

TEST(MinHeap, ExtractsInAscendingOrder) {
    std::mt19937 rng(7);
    for (int size : {1, 2, 5, 10, 11, 50}) {
        auto values = randomVector(rng, size, -100, 100);
        MinHeap heap;
        for (int v : values) heap.insert(v);
        std::vector<int> extracted;
        for (int i = 0; i < size; i++) extracted.push_back(heap.extractMin());
        std::sort(values.begin(), values.end());
        EXPECT_EQ(extracted, values) << "size " << size;
    }
}

TEST(MaxHeap, ThrowsWhenEmpty) {
    MaxHeap heap;
    EXPECT_ANY_THROW(heap.extractMax());
}

TEST(MinHeap, ThrowsWhenEmpty) {
    MinHeap heap;
    EXPECT_ANY_THROW(heap.extractMin());
}
