cmake_minimum_required(VERSION 3.28)
project(paralleling LANGUAGES CXX CUDA)

find_package(CUDAToolkit REQUIRED)

set(CMAKE_CUDA_STANDARD 20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++20")
set(CMAKE_CUDA_FLAGS "${CMAKE_CUDA_FLAGS} -std=c++20")

# Сложение векторов

add_library(addition_gpu_funcs STATIC
        vector_addition/gpu/vector_addition_gpu.cu
        sorting/cpu/bitonic_sort_cpu.cpp
        sorting/cpu/bitonic_sort_cpu.h
)

set_target_properties(addition_gpu_funcs PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
        CUDA_RUNTIME_LIBRARY Static
)

add_executable(paralleling_addition
        vector_addition/cpu/vector_addition_cpu.cpp
        vector_addition/main.cpp
)

target_link_libraries(paralleling_addition PRIVATE
        addition_gpu_funcs
        CUDA::cudart
)

# Сортировка

add_library(sorting_gpu_funcs STATIC
        sorting/gpu/bitonic_sort_gpu.cu
        sorting/cpu/bitonic_sort_cpu.cpp
        sorting/cpu/bitonic_sort_cpu.h
)

set_target_properties(sorting_gpu_funcs PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
        CUDA_RUNTIME_LIBRARY Static
)

add_executable(paralleling_sorting
        sorting/cpu/bitonic_sort_cpu.cpp
        sorting/main.cpp
)

target_link_libraries(paralleling_sorting PRIVATE
        sorting_gpu_funcs
        CUDA::cudart
)

# Расчет пи методом монте-карло

add_library(montecarlo_gpu_funcs
        monte_carlo/gpu/calculate_pi_gpu.cu
        monte_carlo/cpu/calculate_pi_cpu.cpp
        monte_carlo/cpu/calculate_pi_cpu.h)

set_target_properties(montecarlo_gpu_funcs PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
        CUDA_RUNTIME_LIBRARY Static
)

add_executable(paralleling_montecarlo
        monte_carlo/cpu/calculate_pi_cpu.cpp
        monte_carlo/main.cpp)

target_link_libraries(paralleling_montecarlo PRIVATE
        montecarlo_gpu_funcs
        CUDA::cudart
)

