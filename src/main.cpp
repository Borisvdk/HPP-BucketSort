#include "bucket_sort.hpp"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

namespace {

void printVector(const std::vector<int>& values) {
    std::cout << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << values[i];
        if (i + 1 < values.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

bool runIntTest(const std::string& name,
                std::vector<int> input,
                const std::vector<int>& expected) {
    bucketSort(input);
    const bool passed = input == expected;

    std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!passed) {
        std::cout << "  Expected: ";
        printVector(expected);
        std::cout << "\n  Actual:   ";
        printVector(input);
        std::cout << "\n";
    }
    return passed;
}

bool runFloatTest(const std::string& name,
                  std::vector<double> input,
                  const std::vector<double>& expected,
                  int decimalPlaces) {
    bucketSortFloats(input, decimalPlaces);

    bool passed = input.size() == expected.size();
    if (passed) {
        for (std::size_t i = 0; i < input.size(); ++i) {
            if (std::fabs(input[i] - expected[i]) > 1e-9) {
                passed = false;
                break;
            }
        }
    }

    std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << "\n";
    return passed;
}

bool runAllTests() {
    bool allPassed = true;

    allPassed &= runIntTest("Empty array", {}, {});
    allPassed &= runIntTest("Single element", {5}, {5});
    allPassed &= runIntTest("Already sorted", {1, 2, 3, 4, 5}, {1, 2, 3, 4, 5});
    allPassed &= runIntTest("Reverse sorted", {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5});
    allPassed &= runIntTest("With duplicates", {3, 1, 3, 2, 1}, {1, 1, 2, 3, 3});
    allPassed &= runIntTest("Negative numbers", {-5, 3, -1, 0, 2}, {-5, -1, 0, 2, 3});
    allPassed &= runIntTest("Large numbers", {1000000, 1, 999}, {1, 999, 1000000});
    allPassed &= runIntTest("Mixed neg/pos", {-100, 50, -25, 75}, {-100, -25, 50, 75});

    allPassed &= runFloatTest("Float values (2dp)",
                              {3.14, -2.5, 0.0, 1.2},
                              {-2.5, 0.0, 1.2, 3.14},
                              2);

    return allPassed;
}

}  // namespace

int main() {
    const bool passed = runAllTests();

    if (!passed) {
        std::cout << "Some tests failed.\n";
        return 1;
    }

    std::cout << "All tests passed.\n";

    std::vector<int> demo = {97, 3, 100, -25, 0, 12};
    std::cout << "Demo input:  ";
    printVector(demo);
    std::cout << "\n";

    bucketSort(demo);
    std::cout << "Demo output: ";
    printVector(demo);
    std::cout << "\n";

    return 0;
}
