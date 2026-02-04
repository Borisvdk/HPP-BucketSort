#pragma once

#include <vector>

// Bucket sort for integers (handles negative and non-negative values).
void bucketSort(std::vector<int>& arr);

// Bucket sort for floating-point values with a fixed decimal precision.
// Example: decimalPlaces = 2 sorts using two digits after the decimal point.
void bucketSortFloats(std::vector<double>& arr, int decimalPlaces);
