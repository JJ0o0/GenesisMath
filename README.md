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

The library has no external runtime dependencies and is
currently under development.

## Features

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

### Example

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
}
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
- [ ] Matrices
- [ ] Quaternions
- [ ] Geometric transformations
- [ ] Mathematical utilities

## License

GenesisMath is licensed under the [MIT License](LICENSE).