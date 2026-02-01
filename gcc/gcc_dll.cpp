// gcc_dll.cpp
#include "gcc_dll.h"

GCCDLL_API int gcc_fn1(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        if (x[i] > 0) {
            sum += x[i];
        }
    }
    return sum;
}

GCCDLL_API int gcc_fn2(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (x[i] > 0) * x[i];
    }
    return sum;
}

GCCDLL_API int gcc_fn3(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += x[i] & -(x[i] > 0);
    }
    return sum;
}
