#include "calculate_pi_cpu.h"
#include <tuple>
#include <chrono>
#include <random>
#include <thread>
#include <vector>
#include <future>

using namespace std;

int calculate_pi_part(int n, unsigned int seed)
{
    mt19937 gen(seed);
    uniform_real_distribution<double> dis(0.0, 1.0);
    int inside = 0;
    for (int i = 0; i < n; i++)
    {
        double x = dis(gen);
        double y = dis(gen);
        if (x * x + y * y <= 1.0)
            inside++;
    }
    return inside;
}
float calculate_pi_cpu_multithreaded(int n)
{
    const unsigned int num_threads = thread::hardware_concurrency();
    const int chunk_size = n / num_threads;
    vector<future<int>> futures;
    random_device rd;
    for (unsigned int i = 0; i < num_threads; i++)
    {
        int current_chunk = (i == num_threads - 1) ? n - i * chunk_size : chunk_size;
        unsigned int seed = rd() + i; // разные семена для потоков
        futures.push_back(async(launch::async, calculate_pi_part, current_chunk, seed));
    }
    int total_inside = 0;
    for (auto &f : futures)
    {
        total_inside += f.get();
    }
    return 4.0f * static_cast<float>(total_inside) / static_cast<float>(n);
}

tuple<float, double> calculate_pi_on_cpu_and_return_time(int n)
{
    auto start = chrono::high_resolution_clock::now();
    float pi = calculate_pi_cpu_multithreaded(n);
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;
    return make_tuple(pi, diff.count());
}
