// intel_dll.cpp : Defines the exported functions for the DLL.
//

#include "framework.h"
#include "intel_dll.h"

// This is an example of an exported function.
INTELDLL_API int intel_fn1(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        if (x[i] > 0) {
            sum += x[i];
        }
    }
    return sum;
}

INTELDLL_API int intel_fn2(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (x[i] > 0) * x[i];
    }
    return sum;
}

INTELDLL_API int intel_fn3(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += x[i] & -(x[i] > 0);
    }
    return sum;
}
