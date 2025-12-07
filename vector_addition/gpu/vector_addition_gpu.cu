#include "vector_addition_gpu.cuh"
#include <chrono>

using namespace std;

__global__ void vector_addition(const float* v1, const float* v2, float* v3, int N) {

    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < N) {
        v3[idx] = v1[idx] + v2[idx];
    }
}

double calculate_on_gpu_and_return_time(float *a, float *b, float *c, int size) {


    float* d_a; float* d_b; float* d_c;

    cudaMalloc(&d_a, size * sizeof(int));
    cudaMalloc(&d_b, size * sizeof(int));
    cudaMalloc(&d_c, size * sizeof(int));

    cudaMemcpy(d_a, a, size * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, size * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_c, c, size * sizeof(int), cudaMemcpyHostToDevice);

    int threadsPerBlock = 256;
    int blocksPerGrid = (threadsPerBlock + size - 1) / threadsPerBlock;

    const auto start = chrono::high_resolution_clock::now();

    vector_addition<<<blocksPerGrid, threadsPerBlock>>>(d_a, d_b, d_c, size);
    cudaDeviceSynchronize();

    const auto end = chrono::high_resolution_clock::now();

    cudaMemcpy(d_a, a, size * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, size * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_c, c, size * sizeof(int), cudaMemcpyHostToDevice);

    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);

    const chrono::duration<double> diff = end - start;

    return diff.count();
}
