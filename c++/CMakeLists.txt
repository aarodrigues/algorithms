cmake_minimum_required(VERSION 3.25...4.5)
project(algorithms LANGUAGES CXX)

option(ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" ON)
option(BUILD_EXAMPLES "Build the main.cpp demo of each folder" ON)
option(BUILD_TESTING "Build the tests" ON)

# Settings shared by every target: link to it instead of setting global flags.
add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_20)
# Standard C++ only (-std=c++20, not GCC's -std=gnu++20 extensions).
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(project_options INTERFACE /W4)
    if(ENABLE_SANITIZERS)
        target_compile_options(project_options INTERFACE /fsanitize=address)
    endif()
else()
    target_compile_options(project_options INTERFACE -Wall -Wextra)
    if(ENABLE_SANITIZERS)
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined -fno-omit-frame-pointer -g)
        target_link_options(project_options INTERFACE -fsanitize=address,undefined)
    endif()
endif()

# add_study_module(<name>)
#
# Called from each folder's CMakeLists.txt. Creates:
#   <name>       a header-only library with the folder's .hpp files
#   <name>_demo  an executable from the folder's main.cpp (if BUILD_EXAMPLES)
function(add_study_module name)
    file(GLOB headers CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.hpp)
    add_library(${name} INTERFACE)
    target_sources(${name} INTERFACE
        FILE_SET HEADERS BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} FILES ${headers})

    if(BUILD_EXAMPLES AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp)
        add_executable(${name}_demo main.cpp)
        target_link_libraries(${name}_demo PRIVATE ${name} project_options)
    endif()
endfunction()

foreach(dir
        algorithms/AStar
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

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
