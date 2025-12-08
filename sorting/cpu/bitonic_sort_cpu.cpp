#include "bitonic_sort_cpu.h"
#include <chrono>
#include <vector>
#include <future>
#include <stdexcept>

using namespace std;

constexpr int PARALLEL_THRESHOLD = 1 << 14;

void bitonic_merge(std::vector<float>& arr, int low, int cnt, bool ascending) {
    if (cnt > 1) {
        int k = cnt / 2;

        for (int i = low; i < low + k; i++) {
            if ((arr[i] > arr[i + k]) == ascending)
                std::swap(arr[i], arr[i + k]);
        }
        bool do_parallel = (cnt > PARALLEL_THRESHOLD);
        if (do_parallel) {
            auto f1 = std::async(std::launch::async,
                                 [&arr, low, k, ascending]() { bitonic_merge(arr, low, k, ascending); });
            bitonic_merge(arr, low + k, k, ascending);
            f1.get();
        } else {
            bitonic_merge(arr, low, k, ascending);
            bitonic_merge(arr, low + k, k, ascending);
        }
    }
}
void bitonic_sort(std::vector<float>& arr, int low, int cnt, bool ascending) {
    if (cnt > 1) {
        int k = cnt / 2;
        bool do_parallel = (cnt > PARALLEL_THRESHOLD);
        if (do_parallel) {
            auto f1 = std::async(std::launch::async,
                                 [&arr, low, k]() { bitonic_sort(arr, low, k, true); });
            bitonic_sort(arr, low + k, k, false);
            f1.get();
        } else {
            bitonic_sort(arr, low, k, true);
            bitonic_sort(arr, low + k, k, false);
        }
        bitonic_merge(arr, low, cnt, ascending);
    }
}

double bitonic_sort_cpu_and_return_time(float *a, int size) {

    if ((size & (size - 1)) != 0)
        throw std::runtime_error("Bitonic sort requires array size to be a power of 2");
    vector arr(a, a + size);
    const auto start = chrono::high_resolution_clock::now();
    bitonic_sort(arr, 0, size, true);
    const auto end = chrono::high_resolution_clock::now();
    for (int i = 0; i < size; i++)
        a[i] = arr[i];
    return chrono::duration<double>(end - start).count();
}
