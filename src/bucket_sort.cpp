#include "bucket_sort.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>

namespace {

int countDigits(long long value) {
    if (value == 0) {
        return 1;
    }

    int digits = 0;
    long long temp = value;
    while (temp > 0) {
        temp /= 10;
        ++digits;
    }
    return digits;
}

void bucketSortNonNegative(std::vector<long long>& arr) {
    if (arr.empty()) {
        return;
    }

    const long long maxVal = *std::max_element(arr.begin(), arr.end());
    const int maxDigits = countDigits(maxVal);

    std::vector<std::vector<long long>> buckets(10);
    long long divisor = 1;

    for (int digitPos = 0; digitPos < maxDigits; ++digitPos) {
        // Distribution pass
        for (long long num : arr) {
            const int digit = static_cast<int>((num / divisor) % 10);
            buckets[digit].push_back(num);
        }

        // Gathering pass
        std::size_t idx = 0;
        for (int bucketIdx = 0; bucketIdx < 10; ++bucketIdx) {
            for (long long num : buckets[bucketIdx]) {
                arr[idx++] = num;
            }
            buckets[bucketIdx].clear();
        }

        divisor *= 10;
    }
}

void bucketSortSigned(std::vector<long long>& arr) {
    if (arr.empty()) {
        return;
    }

    std::vector<long long> negativesAbs;
    std::vector<long long> nonNegatives;
    negativesAbs.reserve(arr.size());
    nonNegatives.reserve(arr.size());

    for (long long value : arr) {
        if (value < 0) {
            negativesAbs.push_back(std::llabs(value));
        } else {
            nonNegatives.push_back(value);
        }
    }

    if (!negativesAbs.empty()) {
        bucketSortNonNegative(negativesAbs);
    }
    if (!nonNegatives.empty()) {
        bucketSortNonNegative(nonNegatives);
    }

    std::size_t idx = 0;
    for (auto it = negativesAbs.rbegin(); it != negativesAbs.rend(); ++it) {
        arr[idx++] = -(*it);
    }
    for (long long value : nonNegatives) {
        arr[idx++] = value;
    }
}

long long pow10(int exponent) {
    long long result = 1;
    for (int i = 0; i < exponent; ++i) {
        result *= 10;
    }
    return result;
}

}  // namespace

void bucketSort(std::vector<int>& arr) {
    if (arr.empty()) {
        return;
    }

    std::vector<long long> working(arr.begin(), arr.end());
    bucketSortSigned(working);

    for (std::size_t i = 0; i < arr.size(); ++i) {
        arr[i] = static_cast<int>(working[i]);
    }
}

void bucketSortFloats(std::vector<double>& arr, int decimalPlaces) {
    if (arr.empty()) {
        return;
    }
    if (decimalPlaces < 0) {
        decimalPlaces = 0;
    }

    const long long scale = pow10(decimalPlaces);
    std::vector<long long> scaled;
    scaled.reserve(arr.size());

    for (double value : arr) {
        const double scaledValue = value * static_cast<double>(scale);
        scaled.push_back(static_cast<long long>(std::llround(scaledValue)));
    }

    bucketSortSigned(scaled);

    for (std::size_t i = 0; i < arr.size(); ++i) {
        arr[i] = static_cast<double>(scaled[i]) / static_cast<double>(scale);
    }
}
