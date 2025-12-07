#include "bitonic_sort_cpu.h"
#include <chrono>
#include <vector>

using namespace std;

void bitonic_merge(std::vector<float>& arr, int low, int cnt, bool ascending) {
    if (cnt > 1) {
        int k = cnt / 2;
        for (int i = low; i < low + k; i++) {
            if ((arr[i] > arr[i + k]) == ascending)
                std::swap(arr[i], arr[i + k]);
        }
        bitonic_merge(arr, low, k, ascending);
        bitonic_merge(arr, low + k, k, ascending);
    }
}

void bitonic_sort(std::vector<float>& arr, int low, int cnt, bool ascending) {
    if (cnt > 1) {
        int k = cnt / 2;
        bitonic_sort(arr, low, k, true);           // сортируем первую половину по возрастанию
        bitonic_sort(arr, low + k, k, false);      // сортируем вторую половину по убыванию
        bitonic_merge(arr, low, cnt, ascending);   // слияние
    }
}



double bitonic_sort_cpu_and_return_time(float *a, int size) {

    vector arr(a, a+size);

    const auto start = chrono::high_resolution_clock::now();

    bitonic_sort(arr, 0, size, true);

    const auto end = chrono::high_resolution_clock::now();

    a = arr.data();

    return chrono::duration<double>(end - start).count();
}


