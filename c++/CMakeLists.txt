cmake_minimum_required(VERSION 3.16)
project(algorithms CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" ON)
option(BUILD_EXAMPLES "Build the main.cpp demo of each folder" ON)

add_compile_options(-Wall -Wextra)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

if(BUILD_EXAMPLES)
    foreach(dir
            algorithms/BinarySearch
            algorithms/BreadthFirstSearch
            algorithms/DepthFirstSearch
            algorithms/Dijkstra
            algorithms/Memoization
            algorithms/Sorting
            data_structures/ArrayList
            data_structures/AVLTree
            data_structures/BinaryHeap
            data_structures/BinarySearchTree
            data_structures/HashTable
            data_structures/LinkedList
            data_structures/Queue
            data_structures/Stack
            data_structures/Trie)
        add_subdirectory(${dir})
    endforeach()
endif()

enable_testing()
add_subdirectory(tests)
