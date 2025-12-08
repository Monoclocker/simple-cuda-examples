#include "calculate_pi_gpu.cuh"
#include <tuple>
#include <chrono>
#include <curand_kernel.h>

using namespace std;

__global__ void monte_carlo_curand(int n, int *global_hits, unsigned long long seed)
{
    extern __shared__ int shared_hits[];
    int tid = threadIdx.x;
    int gid = blockIdx.x * blockDim.x + tid;
    curandState state;
    curand_init(seed + gid, 0, 0, &state);
    int local_hits = 0;
    for (int i = gid; i < n; i += gridDim.x * blockDim.x)
    {
        float x = curand_uniform(&state);
        float y = curand_uniform(&state);
        local_hits += (x * x + y * y <= 1.0f);
    }
    shared_hits[tid] = local_hits;
    __syncthreads();
    for (int s = blockDim.x / 2; s > 0; s >>= 1)
    {
        if (tid < s)
            shared_hits[tid] += shared_hits[tid + s];
        __syncthreads();
    }
    if (tid == 0)
        atomicAdd(global_hits, shared_hits[0]);
}
float calculate_pi_gpu_curand(const int n)
{
    int *d_hits;
    cudaMalloc(&d_hits, sizeof(int));
    cudaMemset(d_hits, 0, sizeof(int));
    const int blockSize = 256;
    const int numBlocks = min((n + blockSize - 1) / blockSize, 65535);
    size_t sharedMemSize = blockSize * sizeof(int);
    unsigned long long seed = chrono::high_resolution_clock::now().time_since_epoch().count();
    monte_carlo_curand<<<numBlocks, blockSize, sharedMemSize>>>(n, d_hits, seed);
    cudaDeviceSynchronize();
    int h_hits = 0;
    cudaMemcpy(&h_hits, d_hits, sizeof(int), cudaMemcpyDeviceToHost);
    cudaFree(d_hits);
    return 4.0f * float(h_hits) / float(n);
}

tuple<float, double> calculate_pi_on_gpu_and_return_time(int n)
{
    const auto start = chrono::high_resolution_clock::now();
    float pi = calculate_pi_gpu_curand(n);
    const auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    return make_tuple(pi, diff.count());
}
