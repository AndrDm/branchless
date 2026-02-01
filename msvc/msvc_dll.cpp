// msvc_dll.cpp : Defines the exported functions for the DLL.
//

#include "framework.h"
#include "msvc_dll.h"

// This is an example of an exported function.
MSVCDLL_API int msvc_fn1(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        if (x[i] > 0) {
            sum += x[i];
        }
    }
    return sum;
}

MSVCDLL_API int msvc_fn2(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (x[i] > 0) * x[i];
    }
    return sum;
}

MSVCDLL_API int msvc_fn3(int* x, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += x[i] & -(x[i] > 0);
    }
    return sum;
}
