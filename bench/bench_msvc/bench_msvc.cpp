// bench_msvc.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// benchmark.cpp - MSVC benchmark with RDTSC
#include <windows.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <memory>


#define DLL_API __declspec(dllimport)
extern "C" {
    DLL_API int msvc_fn1(int* x, int n);
    DLL_API int msvc_fn2(int* x, int n);
    DLL_API int msvc_fn3(int* x, int n);

    DLL_API int intel_fn1(int* x, int n);
    DLL_API int intel_fn2(int* x, int n);
    DLL_API int intel_fn3(int* x, int n);
    
    DLL_API int gcc_fn1(int* x, int n);
    DLL_API int gcc_fn2(int* x, int n);
    DLL_API int gcc_fn3(int* x, int n);
    
    DLL_API int rust_fn1(int* x, int n);
    DLL_API int rust_fn2(int* x, int n);
    DLL_API int rust_fn3(int* x, int n);
}

/*
static inline unsigned long long rdtsc() {
    unsigned int lo, hi;
    __asm {
        rdtsc
        mov lo, eax
        mov hi, edx
    }
    return ((unsigned long long)hi << 32) | lo;
}
*/
int main() {
    const int SIZE = 4;
    const int ARRAY_SIZE = 1024 * 1024 * SIZE / sizeof(int); // SIZE MB / 4 = 1024K ints for 4 MB
    const int REPS = 1024;

    // 4096-byte aligned allocation
    int* data = (int*)_aligned_malloc(ARRAY_SIZE * sizeof(int), 4096);

    // Fill with random positive/negative values
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(-1000, 1000);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = dist(rng);
    }

    std::vector<unsigned long long> msvc_times1(REPS), msvc_times2(REPS), msvc_times3(REPS);
    std::vector<unsigned long long> gcc_times1(REPS), gcc_times2(REPS), gcc_times3(REPS);
    std::vector<unsigned long long> intel_times1(REPS), intel_times2(REPS), intel_times3(REPS);
    std::vector<unsigned long long> rust_times1(REPS), rust_times2(REPS), rust_times3(REPS);

    // Warmup
    for (int r = 0; r < 5; r++) {
        msvc_fn1(data, ARRAY_SIZE);
        msvc_fn2(data, ARRAY_SIZE);
        msvc_fn3(data, ARRAY_SIZE);
    }

    // Benchmark fn1
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = msvc_fn1(data, ARRAY_SIZE);
        _mm_lfence();
        msvc_times1[r] = __rdtsc() - start;
    }

    // Benchmark fn2  
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = msvc_fn2(data, ARRAY_SIZE);
        _mm_lfence();
        msvc_times2[r] = __rdtsc() - start;
    }

    // Benchmark fn3
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = msvc_fn3(data, ARRAY_SIZE);
        _mm_lfence();
        msvc_times3[r] = __rdtsc() - start;
    }

    // Benchmark fn1
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = intel_fn1(data, ARRAY_SIZE);
        _mm_lfence();
        intel_times1[r] = __rdtsc() - start;
    }

    // Benchmark fn2  
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = intel_fn2(data, ARRAY_SIZE);
        _mm_lfence();
        intel_times2[r] = __rdtsc() - start;
    }

    // Benchmark fn3
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = intel_fn3(data, ARRAY_SIZE);
        _mm_lfence();
        intel_times3[r] = __rdtsc() - start;
    }

    // Benchmark fn1
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = gcc_fn1(data, ARRAY_SIZE);
        _mm_lfence();
        gcc_times1[r] = __rdtsc() - start;
    }

    // Benchmark fn2  
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = gcc_fn2(data, ARRAY_SIZE);
        _mm_lfence();
        gcc_times2[r] = __rdtsc() - start;
    }

    // Benchmark fn3
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = gcc_fn3(data, ARRAY_SIZE);
        _mm_lfence();
        gcc_times3[r] = __rdtsc() - start;
    }

    // Benchmark fn1
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = rust_fn1(data, ARRAY_SIZE);
        _mm_lfence();
        rust_times1[r] = __rdtsc() - start;
    }

    // Benchmark fn2  
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = rust_fn2(data, ARRAY_SIZE);
        _mm_lfence();
        rust_times2[r] = __rdtsc() - start;
    }

    // Benchmark fn3
    for (int r = 0; r < REPS; r++) {
        _mm_lfence();
        unsigned long long start = __rdtsc();
        int result = rust_fn3(data, ARRAY_SIZE);
        _mm_lfence();
        rust_times3[r] = __rdtsc() - start;
    }

    _aligned_free(data);

    // Report minimum ticks
    auto min1 = *std::min_element(msvc_times1.begin(), msvc_times1.end());
    auto min2 = *std::min_element(msvc_times2.begin(), msvc_times2.end());
    auto min3 = *std::min_element(msvc_times3.begin(), msvc_times3.end());

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "Minimum ticks (" << SIZE << "MB, 4096 - byte aligned):\n";
    std::cout << "msvc_fn1 (if):     " << min1 << "\n";
    std::cout << "msvc_fn2 (ternary): " << min2 << "\n";
    std::cout << "msvc_fn3 (bit):    " << min3 << "\n";

    // Report minimum ticks
    min1 = *std::min_element(intel_times1.begin(), intel_times1.end());
    min2 = *std::min_element(intel_times2.begin(), intel_times2.end());
    min3 = *std::min_element(intel_times3.begin(), intel_times3.end());

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "\nIntel:\n";
    std::cout << "intel_fn1 (if):     " << min1 << "\n";
    std::cout << "intel_fn2 (ternary): " << min2 << "\n";
    std::cout << "intel_fn3 (bit):    " << min3 << "\n";

    // Report minimum ticks
    min1 = *std::min_element(gcc_times1.begin(), gcc_times1.end());
    min2 = *std::min_element(gcc_times2.begin(), gcc_times2.end());
    min3 = *std::min_element(gcc_times3.begin(), gcc_times3.end());

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "\nGCC:\n";
    std::cout << "gcc_fn1 (if):     " << min1 << "\n";
    std::cout << "gcc_fn2 (ternary): " << min2 << "\n";
    std::cout << "gcc_fn3 (bit):    " << min3 << "\n";

    // Report minimum ticks
    min1 = *std::min_element(rust_times1.begin(), rust_times1.end());
    min2 = *std::min_element(rust_times2.begin(), rust_times2.end());
    min3 = *std::min_element(rust_times3.begin(), rust_times3.end());

    std::cout << std::fixed << std::setprecision(0);
    std::cout << "\nRust:\n";
    std::cout << "rust_fn1 (if):     " << min1 << "\n";
    std::cout << "rust_fn2 (ternary): " << min2 << "\n";
    std::cout << "rust_fn3 (bit):    " << min3 << "\n";

    return 0;
}

/*
#include <iostream>

int main()
{
    std::cout << "Hello World!\n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
*/