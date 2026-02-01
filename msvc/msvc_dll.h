// The following ifdef block is the standard way of creating macros which make exporting
// from a DLL simpler. All files within this DLL are compiled with the MSVCDLL_EXPORTS
// symbol defined on the command line. This symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see
// MSVCDLL_API functions as being imported from a DLL, whereas this DLL sees symbols
// defined with this macro as being exported.
#ifdef MSVCDLL_EXPORTS
#define MSVCDLL_API extern "C" __declspec(dllexport) 
#else
#define MSVCDLL_API __declspec(dllimport)
#endif

MSVCDLL_API int msvc_fn1(int* x, int n);
MSVCDLL_API int msvc_fn2(int* x, int n);
MSVCDLL_API int msvc_fn3(int* x, int n);