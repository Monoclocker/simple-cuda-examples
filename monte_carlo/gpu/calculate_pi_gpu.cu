#include "calculate_pi_gpu.cuh"
#include <tuple>
#include <chrono>
#include <curand_kernel.h>

using namespace std;

__device__ float fast_rand(unsigned int &state)
{
    state = 1664525u * state + 1013904223u;
    return static_cast<float>(state & 0x00FFFFFF) / 16777216.0f;
}

// Каждый поток делает несколько итераций → меньше overhead
__global__ void monte_carlo_fast(int n, int samples_per_thread, int *global_hits)
{
    unsigned int id = blockIdx.x * blockDim.x + threadIdx.x;

    unsigned int seed = id * 1234567u;

    int local_hits = 0;

#pragma unroll 4
    for (int i = 0; i < samples_per_thread; i++)
    {
        int index = id * samples_per_thread + i;
        if (index >= n) break;

        float x = fast_rand(seed);
        float y = fast_rand(seed);

        if (x * x + y * y <= 1.0f)
            local_hits++;
    }

    // редукция с помощью атомика
    atomicAdd(global_hits, local_hits);
}

float calculate_pi_gpu(const int n)
{
    int *d_hits;
    cudaMalloc(&d_hits, sizeof(int));
    cudaMemset(d_hits, 0, sizeof(int));

    const int blockSize = 256;
    const int numBlocks = (n + blockSize - 1) / blockSize;

    // Каждый поток делает несколько вычислений
    const int samples_per_thread = (n + (blockSize * numBlocks - 1)) / (blockSize * numBlocks);

    monte_carlo_fast<<<numBlocks, blockSize>>>(n, samples_per_thread, d_hits);

    cudaDeviceSynchronize();

    int h_hits = 0;
    cudaMemcpy(&h_hits, d_hits, sizeof(int), cudaMemcpyDeviceToHost);

    cudaFree(d_hits);

    return 4.0f * float(h_hits) / float(n);
}


std::tuple<float, double> calculate_pi_on_gpu_and_return_time(int n)
{
    const auto start = chrono::high_resolution_clock::now();

    float pi = calculate_pi_gpu(n);

    const auto end = chrono::high_resolution_clock::now();

    const chrono::duration<double> diff = end - start;

    return make_tuple(pi, diff.count());
}



