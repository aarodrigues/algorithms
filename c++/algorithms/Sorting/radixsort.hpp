#include <algorithm>
#include <iostream>
#include <sstream>
#include <span>

class RadixSort {
    public:
        
        void countsort(std::span<int> array, const int &pos) {
            int count[10] = {0};
            int digits = 10;
            int array_sorted[array.size()];
            
            for(int i = 0; i < array.size(); i++){
                ++count[(array[i]/pos)%10];
            }
            for(int i = 1; i < digits; i++) {
                count[i] = count[i] + count[i-1];
            }
            for(int i = array.size()-1; i >= 0; i--) {
                array_sorted[--count[(array[i]/pos)%10]] = array[i];
            }
            
            for(int i = 0;i <array.size(); i++) {
                array[i] = array_sorted[i];
            }
        }

        void radixsort(std::span<int> array) {
            if (array.size() <= 1) return;
            const int max = std::ranges::max(array);
            for(int pos=1; (max/pos) > 0; pos*=10){
                countsort(array, pos);
            }
        }
        
        void print(std::span<int> array) {
            std::ostringstream oss;
            for(int i=0; i<array.size(); i++) {
                oss << array[i] << " ";
            }
            std::cout << oss.str() << std::endl;
        }
};