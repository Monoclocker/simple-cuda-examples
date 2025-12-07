#include "vector_addition_cpu.h"
#include <iostream>
#include <vector>
#include <chrono>


using namespace std;

double calculate_on_cpu_and_return_time(float *a, float *b, float *c, int size) {

    const auto start = chrono::high_resolution_clock::now();

    volatile int sink = 0; // чтобы компилятор не оптимизировал цикл
    for (size_t i = 0; i < size; i++) {
        c[i] = a[i] + b[i];
        sink += c[i];
    }

    const auto end = chrono::high_resolution_clock::now();
    const chrono::duration<double> diff = end - start;

    return diff.count();
}
