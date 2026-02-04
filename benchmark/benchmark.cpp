#include "bucket_sort.hpp"

#include <chrono>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

std::vector<int> generateRandomArray(std::size_t size,
                                     int minValue,
                                     int maxValue,
                                     std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(minValue, maxValue);
    std::vector<int> data;
    data.reserve(size);
    for (std::size_t i = 0; i < size; ++i) {
        data.push_back(dist(rng));
    }
    return data;
}

double timeSortOnce(const std::vector<int>& data) {
    std::vector<int> working = data;
    const auto start = std::chrono::high_resolution_clock::now();
    bucketSort(working);
    const auto end = std::chrono::high_resolution_clock::now();

    const std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count();
}

}  // namespace

int main(int argc, char** argv) {
    std::string outputPath = "benchmark_results.csv";

    if (argc >= 3 && std::string(argv[1]) == "--output") {
        outputPath = argv[2];
    }

    const std::vector<std::size_t> sizes = {
        100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000
    };
    const int repetitions = 10;

    std::mt19937 rng(42);

    std::ofstream out(outputPath);
    if (!out) {
        std::cerr << "Failed to open output file: " << outputPath << "\n";
        return 1;
    }

    out << "n,time_ms,time_per_element_ns\n";

    for (std::size_t size : sizes) {
        const auto data = generateRandomArray(size, -100000, 100000, rng);

        double totalMs = 0.0;
        for (int rep = 0; rep < repetitions; ++rep) {
            totalMs += timeSortOnce(data);
        }
        const double avgMs = totalMs / static_cast<double>(repetitions);
        const double timePerElementNs = (avgMs * 1e6) / static_cast<double>(size);

        out << size << "," << avgMs << "," << timePerElementNs << "\n";
        std::cout << "n=" << size << " avg_ms=" << avgMs << "\n";
    }

    std::cout << "Results written to " << outputPath << "\n";
    return 0;
}
