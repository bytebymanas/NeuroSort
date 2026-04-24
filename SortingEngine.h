#ifndef SORTING_ENGINE_H
#define SORTING_ENGINE_H

#include <vector>
#include <algorithm>
#include <chrono>
#include <utility>

struct Metrics {
    long long swaps = 0;
    long long comps = 0;
    double timeMs = 0.0;
};

namespace SortingEngine {

namespace detail {

    inline int partition(std::vector<int>& arr, int lo, int hi, Metrics& m) {
        int pivot = arr[hi];
        int i = lo - 1;
        for (int j = lo; j < hi; ++j) {
            ++m.comps;
            if (arr[j] <= pivot) {
                ++i;
                std::swap(arr[i], arr[j]);
                ++m.swaps;
            }
        }
        std::swap(arr[i + 1], arr[hi]);
        ++m.swaps;
        return i + 1;
    }

    inline void quickSortImpl(std::vector<int>& arr, int lo, int hi, Metrics& m) {
        if (lo < hi) {
            int p = partition(arr, lo, hi, m);
            quickSortImpl(arr, lo, p - 1, m);
            quickSortImpl(arr, p + 1, hi, m);
        }
    }

    inline void merge(std::vector<int>& arr, int lo, int mid, int hi, Metrics& m) {
        std::vector<int> left(arr.begin() + lo, arr.begin() + mid + 1);
        std::vector<int> right(arr.begin() + mid + 1, arr.begin() + hi + 1);
        int i = 0, j = 0, k = lo;
        while (i < (int)left.size() && j < (int)right.size()) {
            ++m.comps;
            if (left[i] <= right[j]) {
                arr[k++] = left[i++];
            } else {
                arr[k++] = right[j++];
            }
            ++m.swaps;
        }
        while (i < (int)left.size()) {
            arr[k++] = left[i++];
            ++m.swaps;
        }
        while (j < (int)right.size()) {
            arr[k++] = right[j++];
            ++m.swaps;
        }
    }

    inline void mergeSortImpl(std::vector<int>& arr, int lo, int hi, Metrics& m) {
        if (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            mergeSortImpl(arr, lo, mid, m);
            mergeSortImpl(arr, mid + 1, hi, m);
            merge(arr, lo, mid, hi, m);
        }
    }

    inline void heapify(std::vector<int>& arr, int n, int i, Metrics& m) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n) {
            ++m.comps;
            if (arr[l] > arr[largest]) largest = l;
        }
        if (r < n) {
            ++m.comps;
            if (arr[r] > arr[largest]) largest = r;
        }
        if (largest != i) {
            std::swap(arr[i], arr[largest]);
            ++m.swaps;
            heapify(arr, n, largest, m);
        }
    }

}

inline Metrics quickSort(std::vector<int>& arr) {
    Metrics m;
    auto start = std::chrono::high_resolution_clock::now();
    if (!arr.empty())
        detail::quickSortImpl(arr, 0, (int)arr.size() - 1, m);
    auto end = std::chrono::high_resolution_clock::now();
    m.timeMs = std::chrono::duration<double, std::milli>(end - start).count();
    return m;
}

inline Metrics mergeSort(std::vector<int>& arr) {
    Metrics m;
    auto start = std::chrono::high_resolution_clock::now();
    if (!arr.empty())
        detail::mergeSortImpl(arr, 0, (int)arr.size() - 1, m);
    auto end = std::chrono::high_resolution_clock::now();
    m.timeMs = std::chrono::duration<double, std::milli>(end - start).count();
    return m;
}

inline Metrics heapSort(std::vector<int>& arr) {
    Metrics m;
    auto start = std::chrono::high_resolution_clock::now();
    int n = (int)arr.size();
    for (int i = n / 2 - 1; i >= 0; --i)
        detail::heapify(arr, n, i, m);
    for (int i = n - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        ++m.swaps;
        detail::heapify(arr, i, 0, m);
    }
    auto end = std::chrono::high_resolution_clock::now();
    m.timeMs = std::chrono::duration<double, std::milli>(end - start).count();
    return m;
}

}

#endif
