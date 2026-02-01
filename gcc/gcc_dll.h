// gcc_dll.h
#ifndef GCC_DLL_H
#define GCC_DLL_H

#ifdef _WIN32
    #ifdef GCCDLL_EXPORTS
        #define GCCDLL_API extern "C" __declspec(dllexport) 
    #else
        #define GCCDLL_API __declspec(dllimport)
    #endif
#else
    #define GCCDLL_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

GCCDLL_API int gcc_fn1(int* x, int n);
GCCDLL_API int gcc_fn2(int* x, int n);
GCCDLL_API int gcc_fn3(int* x, int n);

#ifdef __cplusplus
}
#endif

#endif // GCC_DLL_H

