#define N 100'000'000
#include <iostream>
#include "gpu/bitonic_sort_gpu.cuh"
#include "cpu/bitonic_sort_cpu.h"

using namespace std;

int main() {

    float* a = new float[N];

    for (int i = 0; i < N; i++) {
        a[i] = rand() % N;
    }

    auto cpu_time = bitonic_sort_cpu_and_return_time(a, N);
    cout << "a[0] = " << a[0] << " a[N-1] = " << a[N-1] << endl;
    free(a);


    float* b = new float[N];

    for (int i = 0; i < N; i++) {
        b[i] = rand() % N;
    }

    auto gpu_time = bitonic_sort_gpu_and_return_time(b, N);
    cout << "b[0] = " << b[0] << " b[N-1] = " << b[N-1] << endl;

    free(b);

    cout << "CPU time: " << cpu_time << endl;
    cout << "GPU time: " << gpu_time << endl;

    return 0;

}