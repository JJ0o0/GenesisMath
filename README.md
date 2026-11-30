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
    <img src="https://img.shields.io/badge/version-0.1.0-7C3AED" alt="Version">
    <img src="https://img.shields.io/badge/license-MIT-7C3AED" alt="License">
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

The API documentation is generated with Doxygen and uses
the Doxygen Awesome theme.

Building the documentation requires Doxygen and Graphviz.

```sh
git submodule update --init --recursive
cmake --workflow --preset docs
```

Open `build/docs/docs/html/index.html` in your browser.

## Roadmap

- [x] Vector2
- [x] Vector3
- [ ] Vector4
- [ ] Matrices
- [ ] Quaternions
- [ ] Geometric transformations
- [ ] Mathematical utilities

## License

GenesisMath is licensed under the [MIT License](LICENSE).