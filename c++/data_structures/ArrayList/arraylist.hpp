#pragma once

#include <memory>
#include <stdexcept>

template<class T>
class ArrayList {
    public:

        void add(const T &item) {
            growIfFull();
            array_[elements_numbers++] = item; 
        }

        T get(const int &index) const {
            checkIndex(index);
            return array_[index];
        }

        void remove(const int &index) {
            checkIndex(index);
            for(int i = index; i < elements_numbers-1; i++) {
                array_[i] = array_[i+1];
            }
            elements_numbers--;
        }

        int size() const {
            return elements_numbers;
        }

        void clear() {
            elements_numbers = 0;
            array_size = default_size;
            // Assigning a new array frees the old one, no need of reset()
            array_ = std::make_unique<T[]>(default_size);
        }

    private:

        static const int default_size = 2;
        std::unique_ptr<T[]> array_ = std::make_unique<T[]>(default_size);
        int array_size = default_size;
        int elements_numbers = 0;
    
        void growIfFull() {
            if(elements_numbers < array_size) return;
            array_size *= 2;
            std::unique_ptr<T[]> temp = std::make_unique<T[]>(array_size);
            for(int i = 0; i < elements_numbers; i++) {
                temp[i] = array_[i];
            }
            array_ = std::move(temp);
        }

        void checkIndex(const int &index) const {
            if(index < 0 || index >= elements_numbers) {
                throw std::out_of_range("Index out of range");
            }
        }
};