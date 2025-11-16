#pragma once
#include <chrono>
#include <vector>

using namespace std;

class SortTester {
   private:
    template <typename T>
    void merge(vector<T>& v, int left, int mid, int right) {
        vector<T> mer;
        int i1 = left, i2 = mid + 1;
        while (i1 <= mid || i2 <= right) {
            if (i1 > mid) {
                mer.push_back(v[i2]);
                i2++;
                continue;
            }
            if (i2 > right) {
                mer.push_back(v[i1]);
                i1++;
                continue;
            }
            if (v[i1] <= v[i2]) {
                mer.push_back(v[i1]);
                i1++;
            } else {
                mer.push_back(v[i2]);
                i2++;
            }
        }
        for (int i = left; i <= right; i++) {
            v[i] = mer[i - left];
        }
    }

    template <typename T>
    void insertionSort(vector<T>& v, int left, int right) {
        for (int i = left + 1; i <= right; i++) {
            T key = v[i];
            int j = i - 1;
            while (j >= left && v[j] > key) {
                v[j + 1] = v[j];
                j--;
            }
            v[j + 1] = key;
        }
    }

   public:
    template <typename T>
    void mergeSort(vector<T>& v, int left, int right) {
        if (left >= right) return;

        int mid = (left + right) / 2;
        mergeSort(v, left, mid);
        mergeSort(v, mid + 1, right);

        merge(v, left, mid, right);
    }

    template <typename T>
    void hybridSort(vector<T>& v, int left, int right, int threshold) {
        if (right - left + 1 <= threshold) {
            insertionSort(v, left, right);
            return;
        }

        int mid = (left + right) / 2;
        hybridSort(v, left, mid, threshold);
        hybridSort(v, mid + 1, right, threshold);

        merge(v, left, mid, right);
    }

    template <typename Func>
    long long measureTime(Func sortFunc, vector<int>& v) {
        auto start = std::chrono::high_resolution_clock::now();
        sortFunc();
        auto t = std::chrono::high_resolution_clock::now() - start;
        return std::chrono::duration_cast<std::chrono::microseconds>(t).count();
    }
};
