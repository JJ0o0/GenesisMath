# GenesisMath Performance Report

This document tracks the performance evolution of GenesisMath
throughout its development.

Performance improvements are evaluated using the benchmark
suite introduced in v0.7.0 while preserving mathematical
correctness, numerical accuracy, and API compatibility.

## Benchmark environment

| Configuration | Value |
| ------------- | ----- |
| Processor | AMD Ryzen 3 3200G |
| Operating system | Fedora Linux |
| Architecture | x86-64 |
| Compiler | GCC 16.2.1 (Red Hat 16.2.1-3) |
| Compiler flags | -O3 -DNDEBUG |
| C++ standard | C++20 |
| Build configuration | Release |
| Google Benchmark | 1.9.5 |
| Benchmark instances | 500 |
| Repetitions | 5 |
| Minimum measurement time | 0.1 seconds |

## Performance baseline

The initial performance baseline was collected on December 18,
2026, from source revision `cd4e807`, before the introduction of
targeted performance optimizations.

The baseline contains 2500 individual measurements across
500 benchmark instances.

All reported operation times are median CPU times.

| Stability metric | Result |
| ---------------- | ------ |
| Instances with CV below 1% | 491/500 |
| Instances with CV below 2% | 500/500 |
| Median coefficient of variation | 0.050% |
| Maximum coefficient of variation | 1.920% |

## v0.7.0 to v0.8.0

Status: In development.

### Matrix operations

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| Multiplication | 4x4 float, ColumnMajor | 9.442 ns | TBD | TBD |
| Multiplication | 4x4 float, RowMajor | 5.412 ns | TBD | TBD |
| Multiplication | 4x4 double, ColumnMajor | 11.469 ns | TBD | TBD |
| Multiplication | 4x4 double, RowMajor | 9.022 ns | TBD | TBD |
| Multiplication | 4x4 int, ColumnMajor | 18.759 ns | TBD | TBD |
| Multiplication | 4x4 int, RowMajor | 12.332 ns | TBD | TBD |
| Transposition | 4x4 double, ColumnMajor | 23.039 ns | TBD | TBD |
| Inversion | 4x4 double, RowMajor | 69.885 ns | TBD | TBD |
| Determinant | 4x4 int, RowMajor | 61.575 ns | TBD | TBD |
| Scalar division | 4x4 int, RowMajor | 59.134 ns | TBD | TBD |

### Geometric transformations

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| TRS composition | float, RowMajor | 24.034 ns | TBD | TBD |
| TRS decomposition | float, RowMajor | 59.920 ns | TBD | TBD |
| Normal transformation | float, ColumnMajor | 45.947 ns | TBD | TBD |
| View matrix construction | double, ColumnMajor, LeftHanded | 35.784 ns | TBD | TBD |

### Quaternion operations

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| SLERP | double | 41.030 ns | TBD | TBD |

### Mathematical utilities

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| Refraction | Vector4i | 45.030 ns | TBD | TBD |

## Optimization history

No performance optimizations have been recorded yet.

Each optimization will document:

- The original implementation.
- The identified performance bottleneck.
- The optimization approach.
- Mathematical and numerical implications.
- Benchmark results before and after the modification.
- Performance improvements and regressions.
- Test validation results.
- Associated source revision.

## Measurement methodology

Percentage improvement is calculated as:

    Improvement (%) = (1 - optimized_time / baseline_time) * 100

Speedup is calculated as:

    Speedup = baseline_time / optimized_time

Positive improvement values indicate reduced execution time.
Negative values indicate performance regressions.

Performance comparisons must use equivalent benchmark inputs,
hardware, compiler configurations, and measurement conditions.

## Validation requirements

- Preserve mathematical correctness.
- Preserve existing public API behavior.
- Preserve supported compile-time evaluation.
- Pass Debug and Release test suites.
- Maintain compatibility with supported compilers and platforms.
- Investigate unexpected performance regressions.
- Avoid hardware-specific assumptions without portable alternatives.

## Disclaimer

Microbenchmark results are hardware-dependent and may be affected
by compiler optimizations, processor frequency, memory access
patterns, and measurement overhead.

These results do not represent guaranteed application-level
performance.