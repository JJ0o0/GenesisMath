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

The library provides vector and matrix types designed for
computer graphics, game development, and general linear algebra.

The library has no external runtime dependencies and is
currently under development.

## Features

### Vectors

| Type | Description |
| ---- | ----------- |
| `Vector2` | Two-dimensional floating-point vector |
| `Vector3` | Three-dimensional floating-point vector |
| `Vector4` | Four-dimensional floating-point vector |

Supported operations include:

- Component-wise arithmetic
- Scalar multiplication and division
- Magnitude and squared magnitude
- Distance and squared distance
- Dot product
- Cross product (Vector3)
- Normalization
- Exact component-wise equality
- Mutable and read-only indexed access
- Checked component access through `at()`
- Approximate component-wise equality
- Compile-time dimension and component type information
- Compile-time evaluation of arithmetic and supported geometric operations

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
- Checked and unchecked element access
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

Determinants are computed using direct formulas for small
matrices and the Bareiss algorithm for larger matrices.

Matrix inversion uses Gauss-Jordan elimination with partial
pivoting and returns `std::optional`, allowing inversion
failure to be handled explicitly.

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
| Matrix-vector multiplication | Compatible dimensions from 2 to 4 and matching component types |

Matrix-vector multiplication currently supports the
floating-point vector types `Vector2`, `Vector3`, and `Vector4`.

### Approximate equality

GenesisMath provides approximate floating-point comparison
using combined absolute and relative tolerances.

Approximate equality is available for scalars, vectors,
and floating-point matrices.

```cpp
approx_equal(1.0f, 1.0000001f);

Vector3 a{1.0f, 2.0f, 3.0f};
Vector3 b{1.0f, 2.0f, 3.0000001f};

bool equal = a.approx_equal(b);
```

Custom absolute and relative tolerances can also be supplied:

```cpp
bool equal = a.approx_equal(b, 1e-5f, 1e-4f);
```

Both tolerances default to eight times the machine epsilon
of the corresponding floating-point type.

Approximate comparison does not change the behavior of
the existing equality operators.

### Bounds checking

Vector and matrix access follows a consistent policy
in both Debug and Release configurations.

| Access | Invalid index behavior |
| ------ | ---------------------- |
| Vector `operator[]` | Program termination |
| Matrix `operator()` | Program termination |
| Vector `at()` | Throws `std::out_of_range` |
| Matrix `at()` | Throws `std::out_of_range` |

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

### CMake

Add GenesisMath to your project as a subdirectory:

```cmake
add_subdirectory(GenesisMath)
target_link_libraries(my_target PRIVATE genesis::math)
```

### Manual integration

Since GenesisMath is header-only, you can also add its
`src` directory to your compiler's include paths.

### Vector Example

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

Matrix operations can be evaluated at compile time:

```cpp
#include <genesis/matrices/matrix.hpp>

using namespace genesis::math;

constexpr Matrix2x2 matrix{
    1, 2,
    3, 4
};

static_assert(matrix.trace() == 5.0f);
static_assert(matrix.determinant() == -2.0f);
```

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

The test suite covers runtime behavior, compile-time
evaluation, type constraints, storage layouts, and
mathematical properties.

Tests are disabled by default when configuring the library
without presets. They can be enabled through the
`GENESIS_MATH_BUILD_TESTS` CMake option.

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

## Roadmap

- [x] Vector2
- [x] Vector3
- [x] Vector4
- [x] Matrices
- [ ] Quaternions
- [ ] Geometric transformations
- [ ] Mathematical utilities

## License

GenesisMath is licensed under the [MIT License](LICENSE).