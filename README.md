<p align="center">
    <picture>
        <source media="(prefers-color-scheme: dark)"
                srcset="docs/assets/horizontal-dark.svg">
        <source media="(prefers-color-scheme: light)"
                srcset="docs/assets/horizontal-light.svg">
        <img src="docs/assets/horizontal-light.svg"
             alt="GenesisMath" width="600">
    </picture>
</p>

<p align="center">
    <img src="https://img.shields.io/badge/C%2B%2B-20-7C3AED" alt="C++20">
    <a href="https://github.com/JJ0o0/GenesisMath/releases/latest">
        <img src="https://img.shields.io/github/v/release/JJ0o0/GenesisMath?color=7C3AED" alt="Version">
    </a>
    <img src="https://img.shields.io/badge/license-MIT-7C3AED" alt="License">
    <a href="https://github.com/JJ0o0/GenesisMath/actions/workflows/ci.yml">
        <img src="https://github.com/JJ0o0/GenesisMath/actions/workflows/ci.yml/badge.svg?branch=main" alt="CI">
    </a>
    <a href="https://github.com/JJ0o0/GenesisMath/actions/workflows/docs.yml">
        <img src="https://github.com/JJ0o0/GenesisMath/actions/workflows/docs.yml/badge.svg?branch=main" alt="Docs build">
    </a>
    <a href="https://jj0o0.github.io/GenesisMath/">
        <img src="https://img.shields.io/badge/docs-online-7C3AED" alt="Documentation">
    </a>
</p>

## About

GenesisMath is a header-only C++20 mathematics library built
from scratch for the Genesis Engine. It can also be used as
a standalone library in other C++ projects.

The library provides generic vectors, matrices, quaternions,
geometric transformations, and mathematical utilities for
computer graphics, game development, and general linear algebra.

The library has no external runtime dependencies.

GenesisMath reached its first stable release with v1.0.0,
completing the initial development roadmap and establishing
a stable public API for Genesis Engine and standalone projects.

## Features

### Vectors

GenesisMath provides a generic, fixed-size vector type:

```cpp
Vector<N, T>
```

The dimension `N` must be 2, 3, or 4, and `T` must satisfy the
`Numeric` concept. The component type defaults to `float`.
Named components (`x`, `y`, `z`, and `w`) are available
according to the vector dimension.

| Dimension | Float | Signed integer | Double |
| --------- | ----- | -------------- | ------ |
| 2 | `Vector2` | `Vector2i` | `Vector2d` |
| 3 | `Vector3` | `Vector3i` | `Vector3d` |
| 4 | `Vector4` | `Vector4i` | `Vector4d` |

Other supported numeric component types can be used directly
with the generic vector template.

Supported operations include:

- Component-wise arithmetic
- Scalar multiplication and division
- Magnitude and squared magnitude
- Distance and squared distance
- Dot product
- Cross product (three-dimensional vectors)
- Normalization
- Exact component-wise equality
- Mutable and read-only indexed access
- Checked component access through `at()`
- Approximate component-wise equality for floating-point vectors
- Compile-time dimension and component type information
- Compile-time evaluation of arithmetic and supported geometric operations

Vector multiplication and division are performed component-wise.
Use `dot()` for the dot product and `cross()` for the cross product.

Vector component constructors and scalar arithmetic operators
accept arguments satisfying the `Numeric` concept.

Floating-point arguments and scalars are not accepted for
integral vectors. Accepted arguments are converted to the
vector component type before initialization or arithmetic.

Incompatible argument types are rejected at compile time.
These restrictions follow the same numeric conversion policy
used by matrices.

Geometry operations preserve the component type of floating-point
vectors and promote integral components to `double` before computation.
In-place normalization is available only for floating-point vectors.

| Operation | Requirements |
| --------- | ------------ |
| `cross()` | Three-dimensional vector |
| `normalize()` | Floating-point components |
| `normalized()` | Any supported vector type |
| Unary negation | Signed components |
| `approx_equal()` | Floating-point components |

Integral division by zero and division of the minimum signed
component value by -1 terminate the program. Other integral
arithmetic is not generally checked for overflow.

### Matrices

GenesisMath provides a generic, fixed-size matrix type:

```cpp
Matrix<Rows, Cols, T, Layout>
```

Matrix dimensions, component types, and storage layouts
are determined at compile time.

| Type | Description |
| ---- | ----------- |
| `Matrix<Rows, Cols, T, Layout>` | Generic fixed-size matrix |
| `Matrix2x2` | 2x2 floating-point matrix |
| `Matrix3x3` | 3x3 floating-point matrix |
| `Matrix4x4` | 4x4 floating-point matrix |

Supported operations include:

- Default and variadic initialization
- Indexed and checked element access
- Direct access to underlying storage
- Row-major and column-major storage layouts
- Identity matrix construction
- Equality and strict equality
- Matrix addition and subtraction
- Scalar multiplication and division
- Matrix multiplication
- Matrix-vector multiplication
- Transposition and in-place transposition
- Trace computation
- Determinant computation
- Matrix inversion
- Approximate equality across compatible storage layouts

Matrix operations support compile-time evaluation where
applicable. C++20 concepts and constraints enforce type
and dimension compatibility.

Determinants are computed using direct formulas for square
matrices of orders one through four, including a specialized
4x4 implementation based on complementary minors.

Larger matrices use the Bareiss elimination algorithm.

Matrix inversion uses Gauss-Jordan elimination with partial
pivoting and returns `std::optional`, allowing inversion
failure to be handled explicitly.

Scalar division follows the same division policy as vectors.

Integral division by zero and division of the minimum signed
component value by -1 terminate the program in both Debug
and Release configurations.

Floating-point division follows the underlying floating-point
arithmetic. Divisors are converted to the matrix component
type before division.

### Matrix operation constraints

| Operation | Requirements |
| --------- | ------------ |
| `identity()` | Square matrix |
| `transpose()` | Square matrix |
| `transposed()` | Any supported matrix dimensions |
| `trace()` | Square matrix |
| `determinant()` | Square matrix with signed components |
| `inverse()` | Square floating-point matrix |
| Matrix multiplication | Compatible dimensions and component types |
| Matrix-vector multiplication | Vector dimension equal to matrix columns, 2–4 matrix rows, and matching component types |

Matrix-vector multiplication supports integral and floating-point
vectors with matching matrix component types.

### Quaternions

GenesisMath provides a generic quaternion type:

```cpp
Quaternion<T>
```

Quaternions support floating-point component types (`float`,
`double`, and `long double`). The default component type is
`float`.

Components are ordered as `(w, x, y, z)`, with `w` representing
the real component and `x`, `y`, and `z` representing the
imaginary components. Default construction produces the
multiplicative identity `(1, 0, 0, 0)`.

Supported operations include:

- Component-wise addition and subtraction
- Hamilton product (quaternion multiplication)
- Scalar multiplication and division
- Unary negation, exact equality, and approximate equality
- Indexed component access and checked access through `at()`
- Conjugation and inversion
- Magnitude, squared magnitude, and dot product
- Normalization
- Axis-angle construction
- Three-dimensional vector rotation
- Conversion to and from 3x3 and 4x4 rotation matrices
- Linear, normalized linear, and spherical linear interpolation
  (`lerp()`, `nlerp()`, and `slerp()`)
- Compile-time evaluation of supported operations

Rotations use radians, the right-hand rule, and column vectors.
When composing rotations with the Hamilton product, the right-hand
rotation is applied first.

A quaternion and its negation represent the same rotation, but
component-wise equality and approximate equality do not consider
them equivalent in general.

Matrix conversions support row-major and column-major storage.
Conversion from a matrix assumes a valid rotation block and
does not validate or remove scaling or shear.

`inverse()`, `rotate()`, and conversion to rotation matrices
throw `std::domain_error` when the computed squared magnitude
is zero. Axis-angle construction throws the same exception when
the computed axis magnitude is zero.

For rotation interpolation, `nlerp()` and `slerp()` expect unit
quaternions and choose the shortest rotational path.
Interpolation factors are not clamped.

### Geometric transformations

GenesisMath provides functions for constructing and applying
three-dimensional transformations using homogeneous 4x4 matrices.

| Function | Description |
| -------- | ----------- |
| `translation()` | Constructs a translation matrix |
| `scaling()` | Constructs a scaling matrix |
| `rotation()` | Constructs a rotation matrix from a quaternion |
| `trs()` | Composes translation, rotation, and scaling |
| `decompose_trs()` | Extracts the components of a TRS transformation |
| `transform_point()` | Transforms a point |
| `transform_direction()` | Transforms a direction vector |
| `transform_normal()` | Transforms a surface normal |
| `project_point()` | Transforms a point and performs homogeneous division |
| `look_at()` | Constructs a view matrix |
| `perspective()` | Constructs a perspective projection matrix |
| `orthographic()` | Constructs an orthographic projection matrix |

Transformation functions support floating-point component types
and both matrix storage layouts.

Since v0.8.0, TRS matrices are constructed directly from
the rotation basis, scaling factors, and translation,
avoiding general matrix multiplication.

The `decompose_trs()` function returns `std::optional<TrsComponents<T>>`.
Matrices containing unsupported shear, zero scaling factors,
non-finite components, or a non-affine last row cannot be decomposed.

Surface normals are transformed using the inverse transpose of
the linear transformation. The resulting normal is not automatically
normalized.

#### Coordinate conventions

| Convention | Default | Supported alternatives |
| ---------- | ------- | ---------------------- |
| Matrix storage | Column-major | Row-major |
| Handedness | Right-handed | Left-handed |
| Clip depth range | [0, 1] | [-1, 1] |

View and projection functions support explicit handedness selection.
Perspective and orthographic projections also support configurable
normalized depth ranges.

Right-handed cameras face the negative Z axis. Left-handed cameras
face the positive Z axis.

Angles are expressed in radians. Projection matrices do not apply
vertical-axis inversion.

### Mathematical utilities

GenesisMath provides mathematical constants, angular conversions,
scalar interpolation, and vector geometry utilities.

Mathematical constants are available as variable templates supporting
`float`, `double`, and `long double`. The default type is `float`.

| Constant | Value |
| -------- | ----- |
| `PI` | π |
| `TWO_PI` | 2π |
| `HALF_PI` | π/2 |
| `QUARTER_PI` | π/4 |
| `INV_PI` | 1/π |
| `INV_TWO_PI` | 1/(2π) |
| `DEG_TO_RAD` | π/180 |
| `RAD_TO_DEG` | 180/π |
| `E` | Euler's number |
| `SQRT_TWO` | Square root of two |

#### Angular utilities

| Function | Description |
| -------- | ----------- |
| `degrees_to_radians()` | Converts degrees to radians |
| `radians_to_degrees()` | Converts radians to degrees |
| `wrap_angle()` | Wraps an angle into the interval [-π, π) |

#### Scalar and interpolation utilities

| Function | Description |
| -------- | ----------- |
| `inverse_lerp()` | Computes the relative position of a value within an interval |
| `remap()` | Maps a value from one interval to another |
| `smoothstep()` | Computes a cubic interpolation factor |
| `smootherstep()` | Computes a quintic interpolation factor |
| `saturate()` | Clamps a value to [0, 1] |

Inverse interpolation and range mapping support extrapolation.
Reversed intervals are supported.

The `smoothstep()` and `smootherstep()` functions return interpolation
factors using a normalized input clamped to [0, 1].

#### Vector geometry

| Function | Description |
| -------- | ----------- |
| `angle_between()` | Computes the unsigned angle between two vectors |
| `reflect()` | Reflects a vector across a plane |
| `project()` | Computes the orthogonal projection of a vector |
| `reject()` | Computes the component perpendicular to another vector |
| `refract()` | Computes the refracted direction of a vector |

Vector geometry functions support dimensions 2, 3, and 4.
Integral components are promoted to `double`, while floating-point
component types are preserved.

Geometrically undefined results are represented by `std::nullopt`.
Reflection and projection support non-unit input normals and
directions. Refraction normalizes its inputs internally and returns
`std::nullopt` when total internal reflection occurs.

### Approximate equality

GenesisMath provides approximate floating-point comparison
using combined absolute and relative tolerances.

Approximate equality is available for scalars, floating-point
vectors, floating-point matrices, and quaternions.

```cpp
approx_equal(1.0f, 1.0000001f);

Vector3 a{1.0f, 2.0f, 3.0f};
Vector3 b{1.0f, 2.0f, 3.0000001f};

bool equal = a.approx_equal(b);
```

Custom absolute and relative tolerances can also be supplied:

```cpp
equal = a.approx_equal(b, 1e-5f, 1e-4f);
```

Both tolerances default to eight times the machine epsilon
of the corresponding floating-point type.

Approximate comparison does not change the behavior of
the existing equality operators.

### Bounds checking

Vector, matrix, and quaternion access follows a consistent policy
in both Debug and Release configurations.

| Access | Invalid index behavior |
| ------ | ---------------------- |
| Vector `operator[]` | Program termination |
| Matrix `operator()` | Program termination |
| Quaternion `operator[]` | Program termination |
| Vector `at()` | Throws `std::out_of_range` |
| Matrix `at()` | Throws `std::out_of_range` |
| Quaternion `at()` | Throws `std::out_of_range` |

## Requirements

- C++20-compatible compiler
- CMake 3.25 or later (when using CMake)

## Supported platforms

GenesisMath is tested in Debug and Release configurations
on the following platforms:

| Platform | Compiler |
|----------|----------|
| Linux | GCC, Clang |
| Windows | MSVC |
| macOS | Apple Clang |

## Usage

Clone the repository:

```sh
git clone https://github.com/JJ0o0/GenesisMath.git
```

### CMake integration

GenesisMath provides two methods of CMake integration.
Both expose the same `genesis::math` target.

#### Subdirectory integration

Add GenesisMath to your project as a subdirectory:

```cmake
add_subdirectory(GenesisMath)
target_link_libraries(my_target PRIVATE genesis::math)
```

#### Installation

GenesisMath provides a dedicated installation workflow:

```sh
cmake --workflow --preset install
```

The workflow requires Ninja and installs the library into
`build/install-prefix/` without modifying system directories.

Tests, benchmarks, and documentation generation are disabled
in the installation preset.

To install the library into a custom prefix:

```sh
cmake --install build/install --prefix "/path/to/install"
```

#### Installed package integration

An installed GenesisMath package can be consumed using
CMake's `find_package()` command:

```cmake
find_package(GenesisMath 1.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE genesis::math)
```

When the package is installed outside the standard system
search paths, specify its installation prefix:

```sh
cmake -S . -B build \
    -DCMAKE_PREFIX_PATH="/path/to/install"
```

The imported target automatically propagates the required
include directories and the C++20 compilation requirement.

The installed package is relocatable and architecture-independent.

Starting with v1.0.0, GenesisMath uses the `SameMajorVersion`
CMake package compatibility policy.

The installed version must be equal to or newer than the
requested version, with a matching major version.

### Manual integration

Since GenesisMath is header-only, you can also add its
`src` directory to your compiler's include paths.

Include the main header to access the public API:

```cpp
#include <genesis/math.hpp>
```

### Vector example

```cpp
#include <genesis/math.hpp>

using namespace genesis::math;

int main()
{
    Vector3 a{1.0f, 0.0f, 0.0f};
    Vector3 b{0.0f, 1.0f, 0.0f};

    auto sum = a + b;
    auto dot = a.dot(b);
    auto cross = a.cross(b);
    auto direction = sum.normalized();

    a[0] = 2.0f;
}
```

### Generic vector example

```cpp
#include <genesis/math.hpp>

using namespace genesis::math;

int main()
{
    constexpr Vector2i grid{3, 4};
    static_assert(grid.magnitude_squared() == 25.0);

    const Vector2d direction = grid.normalized();
    const Vector<3, unsigned int> cell{1, 2, 3};
    const Vector<4, long double> precise{1.0L, 2.0L, 3.0L, 4.0L};
}
```

### Matrix example

```cpp
#include <genesis/matrices/matrix.hpp>

using namespace genesis::math;

int main()
{
    const Matrix<2, 3> a{
        1, 2, 3,
        4, 5, 6
    };

    const Matrix<3, 2> b{
        1, 2,
        3, 4,
        5, 6
    };

    auto product = a * b;
    auto transposed = a.transposed();

    auto trace = product.trace();
    auto determinant = product.determinant();

    auto inverse = product.inverse();

    if (inverse.has_value()) {
        auto identity = product * inverse.value();
    }
}
```

### Matrix-vector multiplication

```cpp
#include <genesis/matrices/matrix.hpp>
#include <genesis/vectors/vector4.hpp>

using namespace genesis::math;

int main()
{
    const Matrix4x4 translation{
        1, 0, 0, 5,
        0, 1, 0, 10,
        0, 0, 1, 15,
        0, 0, 0, 1
    };

    const Vector4 position{1, 2, 3, 1};

    auto transformed = translation * position;

    // transformed = {6, 12, 18, 1}
}
```

### Quaternion example

```cpp
#include <genesis/math.hpp>
#include <numbers>

using namespace genesis::math;

int main()
{
    const auto rotation = Quaternion<float>::from_axis_angle(
        Vector3{0.0f, 0.0f, 1.0f},
        std::numbers::pi_v<float> / 2.0f
    );

    const Vector3 direction{1.0f, 0.0f, 0.0f};

    const auto rotated = rotation.rotate(direction);
    // Approximately {0, 1, 0}.

    const auto matrix = rotation.to_matrix3();
    const auto recovered = Quaternion<float>::from_matrix3(matrix);

    const auto halfway = Quaternion<float>::identity().slerp(
        rotation, 0.5f
    );
    // Rotation of 45 degrees around Z.
}
```

### Transformation example

```cpp
#include <genesis/math.hpp>
#include <numbers>

using namespace genesis::math;

int main()
{
    const auto orientation = Quaternion<float>::from_axis_angle(
        Vector3{0.0f, 0.0f, 1.0f},
        std::numbers::pi_v<float> / 2.0f
    );

    const auto model = trs(
        Vector3{5, 0, 0},
        orientation,
        Vector3{2, 2, 2}
    );

    const auto point = transform_point(model, Vector3{1, 0, 0});
    // Approximately {5, 2, 0}.

    const auto direction = transform_direction(
        model, Vector3{1, 0, 0}
    );
    // Approximately {0, 2, 0}.
}
```

### View and projection example

```cpp
#include <genesis/math.hpp>
#include <numbers>

using namespace genesis::math;

int main()
{
    const auto view = look_at(
        Vector3{0, 0, 5},
        Vector3{0, 0, 0},
        Vector3{0, 1, 0}
    );

    const auto projection = perspective(
        std::numbers::pi_v<float> / 2.0f,
        16.0f / 9.0f,
        0.1f,
        100.0f
    );

    const auto projected = project_point(
        projection * view,
        Vector3{0, 0, 0}
    );

    if (projected.has_value()) {
        const auto ndc = projected.value();
    }
}
```

### Mathematical utilities example

```cpp
#include <genesis/math.hpp>

using namespace genesis::math;

int main()
{
    constexpr float radians = degrees_to_radians(90.0f);
    constexpr float degrees = radians_to_degrees(PI<float>);

    const auto wrapped = wrap_angle(PI<float> * 1.5f);
    // Approximately -HALF_PI<float>.

    constexpr auto factor = inverse_lerp(20.0f, 60.0f, 30.0f);
    // 0.25

    constexpr auto mapped = remap(
        30.0f, 20.0f, 60.0f, 0.0f, 100.0f
    );
    // 25

    constexpr auto smooth = smoothstep(0.0f, 1.0f, 0.25f);
    constexpr auto smoother = smootherstep(0.0f, 1.0f, 0.25f);

    constexpr auto clamped = saturate(1.5f);
    static_assert(clamped == 1.0f);
}
```

### Vector geometry example

```cpp
#include <genesis/math.hpp>

using namespace genesis::math;

int main()
{
    const Vector3 incident{1, -2, 0};
    const Vector3 normal{0, 1, 0};

    const auto reflected = reflect(incident, normal);

    if (reflected.has_value()) {
        const auto direction = reflected.value();
        // {1, 2, 0}
    }

    const Vector2i vector{1, 0};
    const Vector2i onto{1, 1};

    const auto projected = project(vector, onto);
    const auto rejected = reject(vector, onto);

    // Both results contain Vector2d values when successful.
}
```

### Storage layouts

Matrices use column-major storage by default.

Row-major storage can be selected explicitly:

```cpp
Matrix<3, 3, float, MatrixLayout::RowMajor> matrix;
```

Matrix elements are initialized in row order regardless
of the underlying storage layout.

Compatible matrices with different storage layouts can
participate in arithmetic operations.

### Compile-time evaluation

Vectors, matrices, quaternions, and selected geometric
transformation operations support constant evaluation in C++20:

```cpp
#include <genesis/math.hpp>

using namespace genesis::math;

constexpr Vector3i vector{1, 2, 3};
static_assert(vector.magnitude_squared() == 14.0);

constexpr Matrix2x2 matrix{
    1, 2,
    3, 4
};

static_assert(matrix.trace() == 5.0f);
static_assert(matrix.determinant() == -2.0f);

constexpr Quaternion<float> i{0, 1, 0, 0};
constexpr Quaternion<float> j{0, 0, 1, 0};

static_assert(i * j == Quaternion<float>{0, 0, 0, 1});

constexpr auto model = trs(
    Vector3{5, 0, 0},
    Quaternion<float>::identity(),
    Vector3{2, 3, 4}
);

static_assert(transform_point(model, Vector3{1, 2, 3}) == Vector3{7, 6, 12});
```

Operations that depend on standard square root or trigonometric
functions do not support portable constant evaluation in C++20.

## Tests

The test suite uses GoogleTest.

To configure, build, and run the tests:

```sh
cmake --workflow --preset debug
```

To run the tests in Release mode:

```sh
cmake --workflow --preset release
```

The test suite covers runtime behavior, compile-time evaluation,
type constraints, storage layouts, mathematical properties,
quaternion operations, affine transformations, TRS decomposition,
view matrices, projection conventions, mathematical constants,
angular utilities, scalar interpolation, and vector geometry.

Tests are disabled by default when configuring the library
without presets. They can be enabled through the
`GENESIS_MATH_BUILD_TESTS` CMake option.

## Performance benchmarks

GenesisMath provides a performance benchmark suite built using
Google Benchmark. The suite measures 74 operation families
across 518 benchmark instances.

| Module | Operations | Benchmark instances |
| ------ | ---------- | ------------------- |
| Vectors | 14 | 117 |
| Matrices | 12 | 210 |
| Quaternions | 22 | 52 |
| Geometric transformations | 12 | 76 |
| Mathematical utilities | 14 | 63 |
| **Total** | **74** | **518** |

The benchmark suite covers different component types,
vector and matrix dimensions, matrix storage layouts,
handedness conventions, and normalized clip depth ranges
where applicable.

### Building benchmarks

To configure and build the benchmarks in Release mode:

```sh
cmake --workflow --preset benchmarks
```

Benchmarks are disabled by default and can be enabled
through the `GENESIS_MATH_BUILD_BENCHMARKS` CMake option.

Google Benchmark is retrieved automatically using CMake
FetchContent when required. It is not a dependency of
the GenesisMath public API.

### Running benchmarks

On Linux and macOS, execute:

```sh
./build/benchmarks/benchmarks/GenesisMathBenchmarks
```

On Windows, the executable has the `.exe` extension.

To list all registered benchmarks:

```sh
./build/benchmarks/benchmarks/GenesisMathBenchmarks --benchmark_list_tests
```

Individual operation families can be selected using filters:

```sh
./build/benchmarks/benchmarks/GenesisMathBenchmarks \
    --benchmark_filter=BM_MatrixMultiplication
```

### Performance baseline

Benchmark results can be exported in JSON format for
performance analysis and regression detection:

```sh
./build/benchmarks/benchmarks/GenesisMathBenchmarks \
    --benchmark_min_time=0.1s \
    --benchmark_repetitions=5 \
    --benchmark_out=build/benchmarks/baseline.json \
    --benchmark_out_format=json
```

Performance comparisons should use equivalent hardware,
compiler configurations, benchmark inputs, and build settings.

Benchmark results are hardware-dependent and are not
intended as universal performance guarantees.

### Performance improvements in v0.8.0

Version 0.8.0 introduces targeted performance optimizations
while preserving the existing public mathematical API.

| Operation | Configuration | v0.7.0 | v0.8.0 | Speedup |
| --------- | ------------- | ------ | ------ | ------- |
| Matrix determinant | 4x4 int, RowMajor | 61.575 ns | 7.723 ns | 7.97x |
| TRS composition | double, ColumnMajor | 22.787 ns | 6.365 ns | 3.58x |
| Matrix multiplication | 4x4 float, ColumnMajor | 9.442 ns | 5.421 ns | 1.74x |
| Quaternion SLERP | double | 41.030 ns | 28.465 ns | 1.44x |
| View matrix construction | float, RowMajor, LeftHanded | 24.110 ns | 20.804 ns | 1.16x |

These results represent median CPU times collected on an
AMD Ryzen 3 3200G using GCC 16.2.1 in Release mode.

The complete comparison includes 500 benchmark configurations
shared between v0.7.0 and v0.8.0.

Experimental optimizations that introduced unacceptable
numerical behavior or inconsistent performance improvements
were rejected.

The complete methodology, results, observed regressions,
and optimization history are available in the
[Performance Report](benchmarks/PERFORMANCE.md).

## Documentation

The API reference is available at the
[GenesisMath documentation website](https://jj0o0.github.io/GenesisMath/).

### Building locally

The documentation is generated with Doxygen 1.18.0 and uses
the Doxygen Awesome theme.

Building it requires Doxygen and Graphviz.

```sh
git submodule update --init --recursive
cmake --workflow --preset docs
```

Open `build/docs/docs/html/index.html` in your browser.

## API stability and versioning

Starting with v1.0.0, GenesisMath follows
[Semantic Versioning](https://semver.org/).

| Version increment | Purpose |
| ----------------- | ------- |
| Major | Breaking public API changes |
| Minor | Backward-compatible additions and improvements |
| Patch | Backward-compatible bug fixes |

The documented public API is intended to remain backward-compatible
throughout the same major release series.

Internal implementation details, including entities within the
`detail` namespace, are not covered by this compatibility policy.

As a header-only library, GenesisMath provides source-level
compatibility rather than binary compatibility guarantees.

## Roadmap

- [x] Vector2
- [x] Vector3
- [x] Vector4
- [x] Matrices
- [x] Generic vectors and numeric component types
- [x] Quaternions
- [x] Geometric transformations
- [x] Additional mathematical utilities
- [x] Performance benchmarks
- [x] Performance optimization
- [x] API stabilization

## License

GenesisMath is licensed under the [MIT License](LICENSE).
