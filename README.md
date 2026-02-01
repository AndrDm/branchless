# branchless
Branched vs Branchless Code Benchmark

Results on i7-4800MQ (Haswell)

```
>bench_msvc.exe

Minimum ticks (4MB, 4096 - byte aligned):
msvc_fn1 (if):     348258
msvc_fn2 (ternary): 456591
msvc_fn3 (bit):    357138

Intel:
intel_fn1 (if):     258315
intel_fn2 (ternary): 257838
intel_fn3 (bit):    257610

GCC:
gcc_fn1 (if):     250604
gcc_fn2 (ternary): 255246
gcc_fn3 (bit):    252180

Rust:
rust_fn1 (if):     250152
rust_fn2 (ternary): 250359
rust_fn3 (bit):    241380
```

