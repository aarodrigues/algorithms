#pragma once

#include <gtest/gtest.h>

#include <functional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace test_helpers {

// Runs `fn` and returns everything it wrote to std::cout.
inline std::string captureStdout(const std::function<void()> &fn) {
    testing::internal::CaptureStdout();
    fn();
    return testing::internal::GetCapturedStdout();
}

// Splits captured output into non-empty lines.
inline std::vector<std::string> lines(const std::string &text) {
    std::vector<std::string> result;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty()) result.push_back(line);
    }
    return result;
}

inline std::vector<int> randomVector(std::mt19937 &rng, int size, int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    std::vector<int> values(size);
    for (auto &value : values) value = dist(rng);
    return values;
}

// Inputs every sorting algorithm should handle: edge cases plus random arrays.
inline std::vector<std::vector<int>> sortingInputs(int min = -1000, int max = 1000) {
    std::vector<std::vector<int>> inputs = {
        {},
        {42},
        {2, 1},
        {1, 2, 3, 4, 5},
        {5, 4, 3, 2, 1},
        {3, 3, 3, 3},
        {5, 1, 5, 1, 5, 1},
        {432, 8, 530, 90, 88, 231, 11, 45, 677, 199},
    };
    std::mt19937 rng(12345);
    for (int size = 1; size <= 64; size *= 2) {
        for (int i = 0; i < 5; i++) inputs.push_back(randomVector(rng, size, min, max));
    }
    return inputs;
}

}  // namespace test_helpers
