# Use an installed GoogleTest if there is one, otherwise download it.
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
    FIND_PACKAGE_ARGS NAMES GTest)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

# None of the data structures free their nodes yet, so LeakSanitizer would fail
# every test. Turn this on once destructors are in place.
option(CHECK_LEAKS "Fail tests on memory leaks (LeakSanitizer)" OFF)
if(CHECK_LEAKS)
    set(asan_env "ASAN_OPTIONS=detect_leaks=1")
else()
    set(asan_env "ASAN_OPTIONS=detect_leaks=0")
endif()

# add_study_test(<module> [<name>]): builds <name>.cpp (default: <module>_test.cpp)
# against the <module> library. Separate executables: several headers define
# classes with the same name (e.g. Graph), so they cannot share a binary, and a
# test file that doesn't compile doesn't stop the others from running.
function(add_study_test module)
    set(name ${module}_test)
    if(ARGC GREATER 1)
        set(name ${ARGV1})
    endif()
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE ${module} project_options GTest::gtest_main)
    # PRE_TEST: list test cases when ctest runs, not at build time. Each case
    # then runs in its own process, so one crash doesn't hide the other results.
    gtest_discover_tests(${name}
        DISCOVERY_MODE PRE_TEST
        PROPERTIES ENVIRONMENT "${asan_env}")
endfunction()

add_study_test(arraylist)
add_study_test(astar)
add_study_test(avltree)
add_study_test(bfs)
add_study_test(binarysearch)
add_study_test(binarysearchtree)
add_study_test(dfs)
add_study_test(dijkstra)
add_study_test(hashtable)
add_study_test(hashtable hashtable_int_values_test)
add_study_test(binaryheap)
add_study_test(linkedlist)
add_study_test(memoization)
add_study_test(queue)
add_study_test(sorting)
add_study_test(stack)
add_study_test(trie)
