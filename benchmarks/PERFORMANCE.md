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
| Multiplication | 4x4 float, ColumnMajor | 9.442 ns | 5.410 ns | +42.70% |
| Multiplication | 4x4 float, RowMajor | 5.412 ns | 5.412 ns | ~0% |
| Multiplication | 4x4 double, ColumnMajor | 11.469 ns | 8.666 ns | +24.43% |
| Multiplication | 4x4 double, RowMajor | 9.022 ns | 9.009 ns | +0.14% |
| Multiplication | 4x4 int, ColumnMajor | 18.759 ns | 12.320 ns | +34.32% |
| Multiplication | 4x4 int, RowMajor | 12.332 ns | 12.287 ns | +0.37% |
| Transposition | 4x4 double, ColumnMajor | 23.039 ns | TBD | TBD |
| Inversion | 4x4 double, RowMajor | 69.885 ns | TBD | TBD |
| Determinant | 4x4 float, ColumnMajor | 21.497 ns | 4.914 ns | +77.14% |
| Determinant | 4x4 float, RowMajor | 27.765 ns | 4.911 ns | +82.31% |
| Determinant | 4x4 double, ColumnMajor | 22.526 ns | 4.922 ns | +78.15% |
| Determinant | 4x4 double, RowMajor | 34.755 ns | 4.921 ns | +85.84% |
| Determinant | 4x4 int, ColumnMajor | 61.555 ns | 7.678 ns | +87.53% |
| Determinant | 4x4 int, RowMajor | 61.575 ns | 7.674 ns | +87.54% |
| Scalar division | 4x4 int, RowMajor | 59.134 ns | TBD | TBD |

### Geometric transformations

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| TRS composition | float, ColumnMajor | 23.374 ns | 8.025 ns | +65.67% |
| TRS composition | float, RowMajor | 24.034 ns | 6.784 ns | +71.77% |
| TRS composition | double, ColumnMajor | 22.787 ns | 7.687 ns | +66.27% |
| TRS composition | double, RowMajor | 24.976 ns | 7.458 ns | +70.14% |
| TRS decomposition | float, ColumnMajor | 59.859 ns | 59.022 ns | +1.40% |
| TRS decomposition | float, RowMajor | 59.920 ns | 57.046 ns | +4.80% |
| TRS decomposition | double, ColumnMajor | 54.945 ns | 54.316 ns | +1.15% |
| TRS decomposition | double, RowMajor | 54.988 ns | 54.494 ns | +0.90% |
| Normal transformation | float, ColumnMajor | 45.947 ns | TBD | TBD |
| View matrix construction | float, ColumnMajor, RightHanded | 25.178 ns | 23.795 ns | +5.49% |
| View matrix construction | float, RowMajor, RightHanded | 25.304 ns | 21.737 ns | +14.09% |
| View matrix construction | float, ColumnMajor, LeftHanded | 25.278 ns | 23.798 ns | +5.85% |
| View matrix construction | float, RowMajor, LeftHanded | 24.110 ns | 19.230 ns | +20.24% |
| View matrix construction | double, ColumnMajor, RightHanded | 33.225 ns | 33.532 ns | -0.92% |
| View matrix construction | double, RowMajor, RightHanded | 31.835 ns | 31.700 ns | +0.43% |
| View matrix construction | double, ColumnMajor, LeftHanded | 35.784 ns | 35.963 ns | -0.50% |
| View matrix construction | double, RowMajor, LeftHanded | 34.330 ns | 34.379 ns | -0.14% |

### Quaternion operations

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| SLERP | float | 25.916 ns | 22.629 ns | +12.68% |
| SLERP | double | 41.030 ns | 36.683 ns | +10.60% |

### Mathematical utilities

| Operation | Configuration | v0.7.0 | v0.8.0 | Improvement |
| --------- | ------------- | ------ | ------ | ----------- |
| Refraction | Vector4i | 45.030 ns | TBD | TBD |

## Optimization history

### Layout-aware matrix multiplication

The original matrix multiplication implementation used
the same loop ordering (`row`, `col`, `k`) for all storage
layouts.

Assembly inspection revealed that the ColumnMajor
implementation generated substantially more register
rearrangement instructions than the RowMajor implementation.

The optimized implementation selects the loop ordering
at compile time according to the result storage layout.

ColumnMajor multiplication now uses the `col`, `k`, `row`
ordering, improving contiguous memory access and enabling
more efficient automatic vectorization.

The RowMajor implementation remains unchanged.

#### Assembly comparison

The following instruction counts represent the measured
loop body for 4x4 single-precision ColumnMajor matrix
multiplication compiled with GCC 16.2.1.

| Instruction | Before | After |
| ----------- | ------ | ----- |
| `mulps` | 16 | 16 |
| `addps` | 16 | 16 |
| `movaps` | 38 | 24 |
| `shufps` | 48 | 16 |
| `unpcklps` | 8 | 0 |
| `movss` | 4 | 0 |
| Loop control | 2 | 2 |
| **Total** | **132** | **74** |

The optimized implementation reduced the instruction count
by 43.94% and achieved a 1.75x speedup for the measured
4x4 single-precision ColumnMajor configuration.

The optimization preserves the public API, supported
matrix dimensions, and accumulation ordering.

No architecture-specific intrinsics or additional compiler
flags were introduced.

### Matrix-vector multiplication: local accumulator experiment

A local scalar accumulator was evaluated for RowMajor
matrix-vector multiplication.

The experiment did not produce meaningful performance
improvements across the tested configurations.

The 4x4 single-precision RowMajor benchmark changed
from 2.978 ns to 2.976 ns.

The alternative implementation was rejected to preserve
code simplicity and avoid unnecessary duplication.

### Matrix transpose experiments

Two alternatives to the original in-place transpose
implementation were evaluated:

- Temporary matrix construction through `transposed()`.
- Manual unrolling with separated reads and writes.

Results for 4x4 RowMajor matrices:

| Component type | Original | Temporary | Unrolled |
| -------------- | -------- | --------- | -------- |
| float | 3.254 ns | 3.965 ns | 3.191 ns |
| double | 23.037 ns | 3.107 ns | 23.118 ns |
| int | 2.700 ns | 3.976 ns | 3.247 ns |

Although temporary matrix construction significantly improved
double-precision performance, it introduced regressions for
other types and changed the temporary storage requirements.

The original implementation was retained pending further
investigation of portable in-place transpose strategies.

### Specialized 4x4 matrix determinant

The original implementation used the generic Bareiss
elimination algorithm for matrices of order four and above.

A specialized closed-form expression based on complementary
2x2 minors was introduced for 4x4 matrices.

The specialized implementation performs 30 multiplications
and 17 additions or subtractions without requiring division,
pivot selection, matrix copies, or iterative elimination.

The specialization is selected at compile time and supports
both ColumnMajor and RowMajor storage layouts.

| Component type | ColumnMajor speedup | RowMajor speedup |
| -------------- | ------------------- | ---------------- |
| float | 4.37x | 5.65x |
| double | 4.58x | 7.06x |
| int | 8.02x | 8.02x |

All six specialized benchmark configurations achieved
a CPU time coefficient of variation below 0.083%.

Additional tests were introduced to validate RowMajor
storage, singular matrices with linearly dependent rows,
and a near-singular floating-point matrix.

The Debug and Release test suites passed successfully.

Floating-point rounding and intermediate arithmetic
overflow remain dependent on the component type and
input values.

The existing implementation for other matrix dimensions
remains unchanged.

No public API changes, architecture-specific intrinsics,
or additional compiler flags were introduced.

### Matrix inversion experiments

Several alternatives to the original Gauss-Jordan elimination
algorithm were evaluated to improve matrix inversion performance.

The experiments included:

- Specialized 4x4 inversion using complementary minors.
- Specialized inversion with one-sided residual validation.
- Specialized inversion with two-sided residual validation.
- Elimination of redundant pivot normalization operations.
- Elimination of redundant row elimination operations.
- Pivot normalization using a guarded reciprocal.

The following results represent median CPU times for
4x4 matrices, expressed in nanoseconds.

| Implementation | float CM | float RM | double CM | double RM |
| -------------- | -------- | -------- | --------- | --------- |
| Original | 63.440 | 63.016 | 68.261 | 69.885 |
| Unvalidated adjugate | 17.895 | 23.197 | 27.942 | 23.665 |
| One-sided validation | 36.971 | 48.623 | 55.335 | 52.907 |
| Two-sided validation | 54.876 | 72.271 | 76.776 | 83.062 |
| Pivot normalization | 55.977 | 57.147 | 59.036 | 66.239 |
| Row elimination | 53.057 | 67.360 | 63.904 | 79.946 |
| Reciprocal pivot | 61.235 | 60.200 | 66.302 | 66.244 |

CM denotes ColumnMajor storage.
RM denotes RowMajor storage.

#### Numerical limitations

Although the initial adjugate implementation achieved
a speedup of up to 3.55x, additional numerical tests
revealed intermediate arithmetic overflow.

A representable determinant does not guarantee that
all components of the adjugate are representable.

Residual validation and a Gauss-Jordan fallback were
introduced to address these limitations in the tested cases.

The final experimental implementation also preserved
constant evaluation through the original algorithm.

However, two-sided residual validation introduced
performance regressions in three of the four measured
4x4 configurations.

#### Gauss-Jordan optimization experiments

Removing redundant arithmetic operations did not
consistently improve execution time.

The pivot normalization and row elimination experiments
introduced significant regressions for several 3x3
and 4x4 configurations.

The guarded reciprocal experiment also introduced
substantial regressions for several 2x2 configurations.

#### Conclusion

The original Gauss-Jordan implementation was retained
due to its simpler implementation and more consistent
measured performance.

All experimental implementations were rejected.

Additional test coverage was retained for:

- Non-symmetric invertible 4x4 matrices.
- Singular 4x4 matrices.
- Large-scale inputs.
- Small-scale inputs.
- Mixed-scale inputs.
- Compile-time matrix inversion.

No public API changes were introduced.

### Direct TRS matrix composition

The original TRS implementation constructed individual
translation, rotation, and scaling matrices and combined
them through two general matrix multiplications.

The optimized implementation exploits the known structure
of affine transformation matrices.

The rotation matrix is constructed first. Its three basis
columns are then multiplied by their corresponding scaling
factors, and the translation is assigned directly to the
last column.

This eliminates two general matrix multiplications and
requires only nine additional scalar multiplications after
rotation matrix construction.

| Component type | ColumnMajor speedup | RowMajor speedup |
| -------------- | ------------------- | ---------------- |
| float | 2.91x | 3.54x |
| double | 2.96x | 3.35x |

Two independent benchmark runs confirmed substantial
performance improvements across all tested configurations.

The transformation order, storage layout, quaternion
handling, and public API are preserved for finite inputs.

Additional tests were introduced for non-uniform negative
scaling and zero-scale transformations.

No architecture-specific intrinsics or additional compiler
flags were introduced.

### View matrix construction: magnitude reuse

The original view matrix construction implementation
evaluated the squared magnitudes of the forward and right
vectors to detect degenerate camera configurations.

The subsequent normalization operations recalculated
these squared magnitudes.

The optimized implementation reuses the previously
computed squared magnitudes and normalizes each vector
by dividing it by the corresponding square root.

This removes two redundant squared magnitude calculations
at the source level while preserving the existing
degeneracy checks and normalization method.

The largest measured improvement was achieved by the
single-precision RowMajor LeftHanded configuration,
reducing execution time from 24.110 ns to 19.230 ns.

Double-precision performance remained approximately unchanged.

All benchmark configurations in the second measurement
achieved a coefficient of variation below 1.3%.

The public API, supported handedness conventions, and
storage layouts remain unchanged.

### TRS decomposition experiments

Normalization using reciprocal scaling factors was evaluated
to reduce the number of scalar divisions.

The experiment did not produce consistent performance
improvements and was rejected to preserve the original
floating-point operation ordering.

A second experiment eliminated redundant finiteness checks
for the last row of the transformation matrix, which is
already validated by the affine matrix check.

This reduced the number of explicit finiteness checks
from sixteen to twelve without changing input validation
requirements.

The largest measured improvement was 4.80% for the
single-precision RowMajor configuration.

The single-precision ColumnMajor measurement exhibited
elevated variability, so its measured improvement
should be interpreted with caution.

The removal of redundant checks was retained.

### Normal transformation: direct transposed access experiment

An alternative implementation was evaluated to avoid
constructing the transposed inverse matrix explicitly.

The experiment multiplied the normal vector by accessing
the inverse matrix through transposed indices directly.

No significant and consistent performance improvements
were observed across the tested configurations.

The single-precision ColumnMajor configuration exhibited
an 8.88% increase in execution time.

The original implementation was retained to preserve code
reuse and mathematical expressiveness.

An additional test covering combined rotation, translation,
and non-uniform scaling was retained.

### SLERP trigonometric simplification

The original spherical interpolation implementation used
three sine evaluations, one inverse cosine evaluation,
and two scalar divisions.

The optimized implementation derives the sine of the
interpolation angle from the quaternion dot product
using a trigonometric identity.

The interpolation weights are then computed using one
sine evaluation, one cosine evaluation, one inverse
cosine evaluation, one square root, and one scalar division.

This reformulation is mathematically equivalent to the
original spherical interpolation expression, although
floating-point rounding may differ.

The shortest-path correction, dot product clamping,
and normalized linear interpolation fallback remain
unchanged.

Performance improved by 12.68% for single precision
and 10.60% for double precision.

Both benchmark configurations achieved a coefficient
of variation below 0.4%.

Additional test coverage was introduced for interpolation
near the spherical interpolation fallback threshold.

No approximation algorithms or architecture-specific
intrinsics were introduced.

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