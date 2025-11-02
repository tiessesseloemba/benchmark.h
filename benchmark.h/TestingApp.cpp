#include "Benchmark.h"
#include <vector>
#include <iostream>

// Naive version (O(n))
std::vector<long long> generateDivisors(long long n) {
    std::vector<long long> result;
    for (long long i = 1; i <= n; ++i) {
        if (n % i == 0) {
            result.push_back(i);
        }
    }
    return result;
}

// Optimized version (O(sqrt(n)))
std::vector<long long> generateDivisors2(long long n) {
    std::vector<long long> smallDivisors;
    std::vector<long long> largeDivisors;

    long long i = 1;
    while (i * i <= n) {
        if (n % i == 0) {
            smallDivisors.push_back(i);
            if (i != n / i) {
                largeDivisors.push_back(n / i);
            }
        }
        ++i;
    }

    // Combine both vectors (sorted result)
    for (int j = largeDivisors.size() - 1; j >= 0; --j) {
        smallDivisors.push_back(largeDivisors[j]);
    }

    return smallDivisors;
}

// Function to measure the average execution time of a function
template <typename Func>
double measureAverageTime(Func func, long long n, int runs) {
    double totalTime = 0.0;

    for (int i = 0; i < runs; ++i) {
        Banchmark<std::chrono::microseconds> timer;
        auto divisors = func(n);
        auto elapsed = timer.elepsed(); // in microseconds
        totalTime += (elapsed / 1e6);   // convert to seconds
    }

    return totalTime / runs; // average time
}

int main() {
    // The values we will test
    std::vector<long long> testValues = { 100000000LL, 1000000000LL, 1000000000000LL, 100000000000000000LL, 1000000000000000000LL, };
    int runs = 10; // number of repetitions for average

    std::cout << "=============================\n";
    std::cout << " Benchmark for Divisor Functions\n";
    std::cout << "=============================\n";

    // --- Naive version ---
    //std::cout << "\n=== Naive version (O(n)) ===\n";
    //for (auto n : testValues) {
      //  std::cout << "Testing n = " << n << " (" << runs << " runs)...\n";
       // double avgTime = measureAverageTime(generateDivisors, n, runs);
       // std::cout << "Average time for n = " << n << " : " << avgTime << " seconds\n";
    //}

    // --- Optimized version ---
    std::cout << "\n=== Optimized version (O(sqrt(n))) ===\n";
    for (auto n : testValues) {
        std::cout << "Testing n = " << n << " (" << runs << " runs)...\n";
        double avgTime = measureAverageTime(generateDivisors2, n, runs);
        std::cout << "Average time for n = " << n << " : " << avgTime << " seconds\n";
    }

    std::cout << "\nAll tests completed.\n";
    return 0;
}