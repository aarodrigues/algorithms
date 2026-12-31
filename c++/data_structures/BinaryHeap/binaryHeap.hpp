#pragma once

#include <functional>  // for std::less / std::greater
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

template<typename Compare>
class BinaryHeap {
    public:

        BinaryHeap() : array_size(default_size), size(0) {
            items = std::make_unique<int[]>(array_size);
        }

        int extract() {
            if (size == 0) throw std::out_of_range("Empty Heap");
            int item = items[0]; 
            size--;
            if (size > 0) {
                items[0] = items[size];  // last item goes to the top
                heapifyDown();       // heapify
            }
            return item;
        }

        void print(){
            for(int i = 0; i < size; i++) {
                std::cout << "Item " << i << std::string(": ") << items[i] << std::endl;
            }
        }

        void  insert(const int &item){
            if(size == array_size) {
                grow();
            }
            items[size++] = item; 
            heapifyUp();
        }

    private:
        std::unique_ptr<int[]> items;
        static constexpr int default_size = 10;
        int array_size;
        int size;
        Compare compare;

        void  heapifyUp(){
            int  index = size - 1;
            while (hasParent(index) && compare(items[index], parent(index)))
            {
                swap(parentIndex(index),index);
                index = parentIndex(index);
            }
        }

        void heapifyDown(){
             int  index = 0;

            while(hasLeftChild(index)) {
                int topChildIndex = leftChildIndex(index);
                if(hasRightChild(index) && compare(rightChild(index), leftChild(index))) {
                    topChildIndex = rightChildIndex(index);
                }
                if(!compare(items[topChildIndex], items[index])) {
                    break;
                }else {
                    swap(index, topChildIndex);
                }
                index = topChildIndex;
            }
        }

        int  leftChildIndex(const int  &parentIndex){
            return 2*parentIndex + 1;
        }

        int  rightChildIndex(const int  &parentIndex){
            return 2*parentIndex + 2;
        }

        int parentIndex(const int &childIndex){
            return (childIndex - 1) / 2;
        }

        bool hasLeftChild(const int &index){
            return leftChildIndex(index) < size;
        }

        bool hasRightChild(const int &index){
            return rightChildIndex(index) < size;
        }

        bool hasParent(const int &index){
            return index > 0;
        }

        int leftChild(const int &index){
            return items[leftChildIndex(index)];
        }

        int rightChild(const int &index){
            return items[rightChildIndex(index)];
        }

        int parent(const int &index){
            return items[parentIndex(index)];
        }

        void grow(){
            array_size *= 2;
            auto bigger = std::make_unique<int[]>(array_size);
            for(int i = 0; i < size; i++) {
                bigger[i] = items[i];
            }
            items = std::move(bigger);
        }

        void swap(const int &indexOne, const int &indexTwo){
            int temp = items[indexOne];
            items[indexOne] = items[indexTwo];
            items[indexTwo] = temp;
        }
};