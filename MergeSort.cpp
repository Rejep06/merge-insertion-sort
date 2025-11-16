#include <fstream>
#include <iostream>

#include "ArrayGenerator.h"
#include "SortTester.h"

using namespace std;

int main() {
    ArrayGenerator generator;
    SortTester tester;

    vector<int> sizes;
    for (int size = 500; size <= 100000; size += 100) {
        sizes.push_back(size);
    }

    vector<int> thresholds = {5, 10, 20, 30, 50};

    auto random_arr = generator.generateRandom(100000);
    auto reverse_arr = generator.generateReverseSorted(100000);
    auto almost_arr = generator.generateAlmostSorted(100000);

    ofstream random_file("random_results.csv");
    ofstream reverse_file("reverse_results.csv");
    ofstream almost_file("almost_results.csv");

    string t = "Size,MergeSort,Hybrid5,Hybrid10,Hybrid20,Hybrid30,Hybrid50\n";

    random_file << t;
    reverse_file << t;
    almost_file << t;

    for (int size : sizes) {
        // cout << size << '\n';
        for (int type = 0; type < 3; type++) {
            vector<int> test_arr;
            ofstream* file;

            switch (type) {
                case 0:
                    test_arr = vector<int>(random_arr.begin(), random_arr.begin() + size);
                    file = &random_file;
                    break;
                case 1:
                    test_arr = vector<int>(reverse_arr.begin(), reverse_arr.begin() + size);
                    file = &reverse_file;
                    break;
                case 2:
                    test_arr = vector<int>(almost_arr.begin(), almost_arr.begin() + size);
                    file = &almost_file;
                    break;
            }

            *file << size;

            // Merge Sort
            auto arr_copy = test_arr;
            long long merge_time = tester.measureTime([&]() {
                tester.mergeSort(arr_copy, 0, arr_copy.size() - 1);
            },
                                                      arr_copy);
            *file << "," << merge_time;

            // Hybrid Sorts с разными threshold
            for (int threshold : thresholds) {
                arr_copy = test_arr;
                long long hybrid_time = tester.measureTime([&]() {
                    tester.hybridSort(arr_copy, 0, arr_copy.size() - 1, threshold);
                },
                                                           arr_copy);
                *file << "," << hybrid_time;
            }
            *file << "\n";
        }
    }

    random_file.close();
    reverse_file.close();
    almost_file.close();
}