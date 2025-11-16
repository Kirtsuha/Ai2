#include <iostream>
#include <vector>
#include <fstream>
#include <functional>
#include "ArrayGenerator.h"
#include "SortAlgorithms.h"
#include "SortTester.h"

int main() {
    ArrayGenerator generator;
    SortAlgorithms sorter;
    SortTester tester;

    std::vector<int> randomBase = generator.generateRandomArray(100000);
    std::vector<int> reverseBase = generator.generateReverseSortedArray(100000);
    std::vector<int> almostBase = generator.generateAlmostSortedArray(100000, 100);

    std::vector<int> sizes;
    for (int size = 500; size <= 100000; size += 100) {
        sizes.push_back(size);
    }

    std::vector<int> thresholds = {5, 10, 20, 30, 50};

    std::ofstream mergeFile("merge_sort_results.csv");
    std::ofstream hybridFile("hybrid_sort_results.csv");

    mergeFile << "Size,Random,Reverse,AlmostSorted\n";
    hybridFile << "Size,Threshold,Random,Reverse,AlmostSorted\n";

    std::cout << "Testing Standard Merge Sort...\n";
    for (int size : sizes) {
        std::vector<int> randomArr = generator.getSubarray(randomBase, size);
        std::vector<int> reverseArr = generator.getSubarray(reverseBase, size);
        std::vector<int> almostArr = generator.getSubarray(almostBase, size);

        long long randomTime = tester.measureAverageTime(randomArr,
            [&](std::vector<int>& arr, int l, int r) { sorter.mergeSort(arr, l, r); });

        long long reverseTime = tester.measureAverageTime(reverseArr,
            [&](std::vector<int>& arr, int l, int r) { sorter.mergeSort(arr, l, r); });

        long long almostTime = tester.measureAverageTime(almostArr,
            [&](std::vector<int>& arr, int l, int r) { sorter.mergeSort(arr, l, r); });

        mergeFile << size << "," << randomTime << "," << reverseTime << "," << almostTime << "\n";

        if (size % 10000 == 0) {
            std::cout << "Size " << size << " completed\n";
        }
    }

    std::cout << "Testing Hybrid Merge+Insertion Sort...\n";
    for (int threshold : thresholds) {
        for (int size : sizes) {
            std::vector<int> randomArr = generator.getSubarray(randomBase, size);
            std::vector<int> reverseArr = generator.getSubarray(reverseBase, size);
            std::vector<int> almostArr = generator.getSubarray(almostBase, size);

            long long randomTime = tester.measureAverageTime(randomArr,
                [&](std::vector<int>& arr, int l, int r) { sorter.hybridSort(arr, l, r, threshold); });

            long long reverseTime = tester.measureAverageTime(reverseArr,
                [&](std::vector<int>& arr, int l, int r) { sorter.hybridSort(arr, l, r, threshold); });

            long long almostTime = tester.measureAverageTime(almostArr,
                [&](std::vector<int>& arr, int l, int r) { sorter.hybridSort(arr, l, r, threshold); });

            hybridFile << size << "," << threshold << "," << randomTime << "," << reverseTime << "," << almostTime << "\n";
        }
        std::cout << "Threshold " << threshold << " completed\n";
    }

    mergeFile.close();
    hybridFile.close();
    std::cout << "Experiments completed successfully!\n";

    return 0;
}