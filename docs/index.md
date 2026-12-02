# GenesisMath

<div>
    <img class="genesis-banner genesis-banner-light"
         src="horizontal-light.svg" alt="GenesisMath">
    <img class="genesis-banner genesis-banner-dark"
         src="horizontal-dark.svg" alt="GenesisMath">
</div>

GenesisMath is a header-only C++20 math library developed
for the Genesis Engine. It can be used independently of
the engine and has no external runtime dependencies.

The library currently provides 2D, 3D and 4D vector types.

## Features

| Type | Header |
| ---- | ------ |
| @ref genesis::math::Vector2 | `genesis/vectors/vector2.hpp` |
| @ref genesis::math::Vector3 | `genesis/vectors/vector3.hpp` |
| @ref genesis::math::Vector4 | `genesis/vectors/vector4.hpp` |

All vector types use `float` components and support:

- Arithmetic operators with vectors and scalars.
- Magnitude and squared magnitude.
- Distance and squared distance.
- Dot product.
- Normalization.
- Exact component-wise equality.

Vector3 also implements the cross product.

Vector multiplication and division are performed component-wise.
Use `dot()` for the dot product and `cross()` (Vector3 only) 
for the cross product.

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

\code{.sh}
git clone https://github.com/JJ0o0/GenesisMath.git
\endcode

Add the `src` directory to your compiler's include paths
and include the main header:

\code{.cpp}
#include <genesis/math.hpp>
\endcode

### CMake

GenesisMath can be included as a CMake subproject:

\code{.cmake}
add_subdirectory(GenesisMath)
target_link_libraries(my_target PRIVATE genesis::math)
\endcode

The library requires a C++20 compiler. CMake 3.25 or later
is required when using the provided CMake configuration.

## Tests

The test suite uses GoogleTest. Debug and Release presets
are provided in `CMakePresets.json`.

To build and run the tests:

\code{.sh}
cmake --workflow --preset debug
\endcode

For a Release build:

\code{.sh}
cmake --workflow --preset release
\endcode

## Documentation

The API documentation is generated with Doxygen.
Graphviz is used for diagrams.

To build the documentation locally, initialize the theme
submodule and run the documentation preset:

\code{.sh}
git submodule update --init --recursive
cmake --workflow --preset docs
\endcode

The generated HTML files are located in
`build/docs/docs/html/`.

## Roadmap

- [x] Vector2
- [x] Vector3
- [x] Vector4
- [ ] Matrices
- [ ] Quaternions
- [ ] Transformations
- [ ] Math utilities

The library is under development. The API may change
between releases.

## Source

[GitHub repository](https://github.com/JJ0o0/GenesisMath)
