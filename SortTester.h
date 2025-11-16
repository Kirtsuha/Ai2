
#ifndef SORTTESTER_H
#define SORTTESTER_H

#include <vector>
#include <chrono>
#include <functional>

class SortTester {
public:
    long long measureTime(std::vector<int> arr,
                         std::function<void(std::vector<int>&, int, int)> sortFunc) {
        auto start = std::chrono::high_resolution_clock::now();
        sortFunc(arr, 0, arr.size() - 1);
        auto elapsed = std::chrono::high_resolution_clock::now() - start;
        return std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
    }

    long long measureAverageTime(std::vector<int> arr,
                                std::function<void(std::vector<int>&, int, int)> sortFunc,
                                int runs = 5) {
        long long total = 0;
        for (int i = 0; i < runs; i++) {
            std::vector<int> copy = arr;
            total += measureTime(copy, sortFunc);
        }
        return total / runs;
    }
};

#endif //SORTTESTER_H
