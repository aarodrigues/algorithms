# Use the system GoogleTest if available, otherwise download it.
find_package(GTest CONFIG QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(googletest)
endif()

include(GoogleTest)

# None of the data structures free their nodes yet, so LeakSanitizer would fail
# every test. Turn this on once destructors are in place.
option(CHECK_LEAKS "Fail tests on memory leaks (LeakSanitizer)" OFF)
if(CHECK_LEAKS)
    set(ASAN_ENV "ASAN_OPTIONS=detect_leaks=1")
else()
    set(ASAN_ENV "ASAN_OPTIONS=detect_leaks=0")
endif()

# One executable per test file: several headers define classes with the same
# name (e.g. Graph), so they cannot share a translation unit or binary.
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*_test.cpp)
foreach(source ${TEST_SOURCES})
    get_filename_component(name ${source} NAME_WE)
    add_executable(${name} ${source})
    target_include_directories(${name} PRIVATE ${PROJECT_SOURCE_DIR})
    target_link_libraries(${name} PRIVATE GTest::gtest_main)
    # PRE_TEST: list test cases when ctest runs, not at build time. Each case
    # then runs in its own process, so one crash doesn't hide the other results.
    gtest_discover_tests(${name} DISCOVERY_MODE PRE_TEST
                         PROPERTIES ENVIRONMENT "${ASAN_ENV}")
endforeach()
