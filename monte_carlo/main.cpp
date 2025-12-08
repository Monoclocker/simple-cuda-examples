#include "cpu/calculate_pi_cpu.h"
#include "gpu/calculate_pi_gpu.cuh"
#include <tuple>
#include <iostream>
#define N 700000000
using namespace std;

int main() {

    tuple<double, double> pi_cpu = calculate_pi_on_cpu_and_return_time(N);
    tuple<double, double> pi_gpu = calculate_pi_on_gpu_and_return_time(N);

    auto [pi_cpu_value, cpu_time] = pi_cpu;
    auto [pi_gpu_value, gpu_time] = pi_gpu;

    cout << "CPU time = " << cpu_time << " Value = " << pi_cpu_value << endl;
    cout << "GPU time = " << gpu_time << " Value = " << pi_gpu_value << endl;

    return 0;
}