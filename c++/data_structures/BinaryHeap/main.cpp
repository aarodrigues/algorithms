#include <cstdlib>
#include <functional>
#include <iostream>
#include <stdexcept>
#include "binaryHeap.hpp"

using MinHeap = BinaryHeap<std::less<int>>;     // smallest on top
using MaxHeap = BinaryHeap<std::greater<int>>;  // largest on top

int main()
{
    std::cout << "Binary Heap demo\n";

    /*
     * The same values go into both heaps: 40 10 30 50 20
     *
     * The heap is stored in an array. For the item at index i:
     *   left child = 2i + 1, right child = 2i + 2, parent = (i - 1) / 2
     *
     *   Min-heap          Max-heap
     *       10                50
     *      /  \              /  \
     *    20    30          40    30
     *   /  \              /  \
     *  50   40          10    20
     */
    MinHeap min;
    MaxHeap max;
    for (int value : {40, 10, 30, 50, 20}) {
        min.insert(value);
        max.insert(value);
    }

    std::cout << "\n== Min-heap array ==\n";
    min.print();
    std::cout << "\n== Max-heap array ==\n";
    max.print();

    // extract() always removes the top, so the items come out sorted.
    std::cout << "\nMin-heap extracts:";
    for (int i = 0; i < 5; i++) std::cout << ' ' << min.extract();
    std::cout << "\nMax-heap extracts:";
    for (int i = 0; i < 5; i++) std::cout << ' ' << max.extract();
    std::cout << '\n';

    // The array starts with room for 10 items and doubles when it is full.
    MinHeap big;
    for (int value = 15; value >= 1; value--) big.insert(value);
    std::cout << "\nAfter inserting 15..1 (array grew past 10): top is " << big.extract() << '\n';

    // Mixing insert and extract: the top is always the current max.
    MaxHeap tasks;
    tasks.insert(3);
    tasks.insert(8);
    std::cout << "\nMax of {3, 8}: " << tasks.extract() << '\n';
    tasks.insert(5);
    std::cout << "Max of {3, 5}: " << tasks.extract() << '\n';

    // Any comparison works, not only std::less / std::greater.
    struct CloserToZero {
        bool operator()(int a, int b) const { return std::abs(a) < std::abs(b); }
    };
    BinaryHeap<CloserToZero> closest;
    for (int value : {-9, 4, -1, 7, -5}) closest.insert(value);
    std::cout << "\nCloser to zero first:";
    for (int i = 0; i < 5; i++) std::cout << ' ' << closest.extract();
    std::cout << '\n';

    // Extracting from an empty heap throws.
    MinHeap empty;
    try {
        empty.extract();
    } catch (const std::out_of_range &error) {
        std::cout << "\nExtract from empty heap: " << error.what() << '\n';
    }

    return 0;
}
