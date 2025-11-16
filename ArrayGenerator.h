#ifndef ARRAYGENERATOR_H
#define ARRAYGENERATOR_H

#include <vector>
#include <random>
#include <algorithm>

class ArrayGenerator {
private:
    std::mt19937 gen;
    
public:
    ArrayGenerator() : gen(std::random_device{}()) {}

    std::vector<int> generateRandomArray(int size, int minVal = 0, int maxVal = 6000) {
        std::vector<int> arr(size);
        std::uniform_int_distribution<int> dist(minVal, maxVal);
        for (int i = 0; i < size; i++) {
            arr[i] = dist(gen);
        }
        return arr;
    }
    std::vector<int> generateReverseSortedArray(int size) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; i++) {
            arr[i] = size - i;
        }
        return arr;
    }

    std::vector<int> generateAlmostSortedArray(int size, int swaps = 10) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; i++) {
            arr[i] = i + 1;
        }
        
        std::uniform_int_distribution<int> dist(0, size - 1);
        for (int i = 0; i < swaps; i++) {
            int idx1 = dist(gen);
            int idx2 = dist(gen);
            std::swap(arr[idx1], arr[idx2]);
        }
        return arr;
    }

    std::vector<int> getSubarray(const std::vector<int>& source, int size) {
        return std::vector<int>(source.begin(), source.begin() + size);
    }
};

#endif //ARRAYGENERATOR_H