#pragma once

#include <iostream>
#include <stdexcept>

class Memoization {
    public:

        long long fibonacci(long long num) {
            if(num >= size) {
                throw std::invalid_argument("Number is out of bounds.");
            }

            if(num <= 0)
                return 0;
            if(num == 1)
                return 1;
            else if(memoFib[num] == 0) {
                memoFib[num] = fibonacci(num - 1) + fibonacci(num - 2);
            }
            return memoFib[num];
        }

        long long factorial(long long num) {
            if(num < 0 || num >= size) {
                throw std::invalid_argument("Invalid input.");
            }
            if(num <= 1) {
                return 1;
            }
            
            if(memoFact[num] == 0){
                memoFact[num] = num * factorial(num - 1);
            }
            return memoFact[num];
        }
    private:
        static constexpr int size = 20;
        long long memoFib[size] = {0};
        long long memoFact[size] = {0};
};