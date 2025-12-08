#include "vector_addition_cpu.h"
#include <vector>
#include <chrono>
#include <thread>

using namespace std;

double calculate_on_cpu_and_return_time(float* a, float* b, float* c, int size) {
    const auto start = chrono::high_resolution_clock::now();
    unsigned int threads = thread::hardware_concurrency();
    if (threads == 0) threads = 4;
    vector<thread> workers;
    workers.reserve(threads);
    int chunk = size / threads;
    volatile int sink = 0;
    std::mutex sink_mutex;
    for (unsigned t = 0; t < threads; t++) {
        int begin = t * chunk;
        int end   = (t == threads - 1) ? size : begin + chunk;
        workers.emplace_back([&, begin, end]() {
            int local_sink = 0;
            for (int i = begin; i < end; i++) {
                c[i] = a[i] + b[i];
                local_sink += (int)c[i];
            }
            lock_guard lock(sink_mutex);
            sink += local_sink;
        });
    }
    for (auto& th : workers) th.join();
    const auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double>(end - start).count();
}
