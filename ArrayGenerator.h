#pragma once
#include <algorithm>
#include <random>
#include <vector>

using namespace std;

class ArrayGenerator {
   private:
    mt19937 gen;

   public:
    ArrayGenerator() : gen(random_device{}()) {}

    vector<int> generateRandom(int size, int min_val = 0, int max_val = 6000) {
        vector<int> arr(size);
        uniform_int_distribution<int> dist(min_val, max_val);
        for (int i = 0; i < size; i++) {
            arr[i] = dist(gen);
        }
        return arr;
    }

    vector<int> generateReverseSorted(int size) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; i++) {
            arr[i] = size - i;
        }
        return arr;
    }

    vector<int> generateAlmostSorted(int size, int swaps = 10) {
        vector<int> arr(size);
        for (int i = 0; i < size; i++) {
            arr[i] = i + 1;
        }

        uniform_int_distribution<int> dist(0, size - 1);
        for (int i = 0; i < swaps; i++) {
            int idx1 = dist(gen);
            int idx2 = dist(gen);
            swap(arr[idx1], arr[idx2]);
        }
        return arr;
    }
};
