#include <iostream>
#include <ostream>

#include "cpu/vector_addition_cpu.h"
#include "gpu/vector_addition_gpu.cuh"

#define N 500'000'000

using namespace std;

int main() {

    float* a = new float[N];
    float* b = new float[N];

    float* c_cpu = new float[N];
    float* c_gpu = new float[N];
    for (int i = 0; i < N; i++) {
        a[i] = 1.0f;
        b[i] = 2.0f;
    }

    auto cpu_time = calculate_on_cpu_and_return_time(a, b, c_cpu, N);
    auto gpu_time = calculate_on_gpu_and_return_time(a, b, c_gpu, N);

    std::cout << "CPU time: " << cpu_time << std::endl;
    std::cout << "GPU time: " << gpu_time << std::endl;

    return 0;
}