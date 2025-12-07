#include "bitonic_sort_gpu.cuh"
#include <chrono>

using namespace std;

__device__ inline void swap(float &a, float &b) noexcept {
    float tmp = a;
    a = b;
    b = tmp;
}

__global__ void bitonic_sort_step(float* data, int j, int k, int N) {
    unsigned int idx = threadIdx.x + blockDim.x * blockIdx.x;
    if (idx >= N) return;

    unsigned int ixj = idx ^ j;

    if (ixj > idx) {
        if ((idx & k) == 0) {
            if (data[idx] > data[ixj])
                swap(data[idx], data[ixj]);
        } else {
            if (data[idx] < data[ixj])
                swap(data[idx], data[ixj]);
        }
    }
}

void bitonic_sort_gpu(float* h_data, int N) {
    float* d_data;
    cudaMalloc(&d_data, N * sizeof(float));
    cudaMemcpy(d_data, h_data, N * sizeof(float), cudaMemcpyHostToDevice);

    int threadsPerBlock = 256;
    int blocks = (N + threadsPerBlock - 1) / threadsPerBlock;

    for (int k = 2; k <= N; k <<= 1) {
        for (int j = k >> 1; j > 0; j >>= 1) {
            bitonic_sort_step<<<blocks, threadsPerBlock>>>(d_data, j, k, N);
            cudaDeviceSynchronize();
        }
    }

    cudaMemcpy(h_data, d_data, N * sizeof(float), cudaMemcpyDeviceToHost);
    cudaFree(d_data);
}

double bitonic_sort_gpu_and_return_time(float *a, int size) {

    const auto start = chrono::high_resolution_clock::now();

    bitonic_sort_gpu(a, size);

    const auto end = chrono::high_resolution_clock::now();

    return chrono::duration<double>(end - start).count();
}