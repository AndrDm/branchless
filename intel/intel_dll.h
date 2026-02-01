// The following ifdef block is the standard way of creating macros which make exporting
// from a DLL simpler. All files within this DLL are compiled with the INTELDLL_EXPORTS
// symbol defined on the command line. This symbol should not be defined on any project
// that uses this DLL. This way any other project whose source files include this file see
// INTELDLL_API functions as being imported from a DLL, whereas this DLL sees symbols
// defined with this macro as being exported.
#ifdef INTELDLL_EXPORTS
#define INTELDLL_API extern "C" __declspec(dllexport)
#else
#define INTELDLL_API __declspec(dllimport)
#endif

INTELDLL_API int intel_fn1(int* x, int n);
INTELDLL_API int intel_fn2(int* x, int n);
INTELDLL_API int intel_fn3(int* x, int n);
