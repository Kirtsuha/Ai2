
#ifndef SORTALGORITHMS_H
#define SORTALGORITHMS_H

#include <vector>
#include <algorithm>

class SortAlgorithms {
private:
    void insertionSort(std::vector<int>& arr, int left, int right) {
        for (int i = left + 1; i <= right; i++) {
            int key = arr[i];
            int j = i - 1;
            while (j >= left && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    void merge(std::vector<int>& arr, int left, int mid, int right) {
        std::vector<int> temp(right - left + 1);
        int i = left, j = mid + 1, k = 0;

        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
            }
        }

        while (i <= mid) temp[k++] = arr[i++];
        while (j <= right) temp[k++] = arr[j++];

        for (int idx = 0; idx < k; idx++) {
            arr[left + idx] = temp[idx];
        }
    }

public:
    void mergeSort(std::vector<int>& arr, int left, int right) {
        if (left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }

    void hybridSort(std::vector<int>& arr, int left, int right, int threshold) {
        if (right - left + 1 <= threshold) {
            insertionSort(arr, left, right);
            return;
        }

        int mid = left + (right - left) / 2;
        hybridSort(arr, left, mid, threshold);
        hybridSort(arr, mid + 1, right, threshold);
        merge(arr, left, mid, right);
    }
};

#endif //SORTALGORITHMS_H
