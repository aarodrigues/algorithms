#include <algorithm>

#include "test_helpers.hpp"
#include "algorithms/Sorting/bubblesort.hpp"
#include "algorithms/Sorting/insertionsort.hpp"
#include "algorithms/Sorting/mergesort.hpp"
#include "algorithms/Sorting/quicksort.hpp"
#include "algorithms/Sorting/radixsort.hpp"
#include "algorithms/Sorting/selectionsort.hpp"

using test_helpers::sortingInputs;

// Sorts a copy of every input with `sort` and compares it with std::sort.
template <typename SortFn>
void expectSortsLikeStdSort(SortFn sort, const std::vector<std::vector<int>> &inputs) {
    for (const auto &input : inputs) {
        std::vector<int> actual = input;
        std::vector<int> expected = input;
        std::sort(expected.begin(), expected.end());
        sort(actual.data(), static_cast<int>(actual.size()));
        EXPECT_EQ(actual, expected) << "input size " << input.size();
    }
}

TEST(Sorting, BubbleSort) {
    BubbleSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.sort(a, n); }, sortingInputs());
}

TEST(Sorting, InsertionSort) {
    InsertionSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.sort(a, n); }, sortingInputs());
}

TEST(Sorting, SelectionSort) {
    SelectionSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.sort(a, n); }, sortingInputs());
}

TEST(Sorting, MergeSort) {
    MergeSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.sort(a, n); }, sortingInputs());
}

TEST(Sorting, QuickSort) {
    QuickSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.sort(a, n); }, sortingInputs());
}

// This radix sort works on non-negative numbers only.
TEST(Sorting, RadixSortNonNegative) {
    RadixSort sorter;
    expectSortsLikeStdSort([&](int *a, int n) { sorter.radixsort(a, n); }, sortingInputs(0, 100000));
}
