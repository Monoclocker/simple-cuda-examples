#include "calculate_pi_cpu.h"
#include <tuple>
#include <chrono>
#include <random>

using namespace std;

float calculate_pi_cpu(int n)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution dis(0.0, 1.0);

    int inside = 0;

    for (int i = 0; i < n; i++)
    {
        const double x = dis(gen);
        const double y = dis(gen);

        if (x * x + y * y <= 1.0)
            inside++;
    }

    return 4.0f * static_cast<float>(inside) / static_cast<float>(n);
}

std::tuple<float, double> calculate_pi_on_cpu_and_return_time(int n)
{
    const auto start = chrono::high_resolution_clock::now();

    float pi = calculate_pi_cpu(n);

    const auto end = chrono::high_resolution_clock::now();
    const chrono::duration<double> diff = end - start;

    return make_tuple(pi, diff.count());
}
