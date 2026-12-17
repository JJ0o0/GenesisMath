# GenesisMath

<div>
    <img class="genesis-banner genesis-banner-light"
         src="horizontal-light.svg" alt="GenesisMath">
    <img class="genesis-banner genesis-banner-dark"
         src="horizontal-dark.svg" alt="GenesisMath">
</div>

GenesisMath is a header-only C++20 mathematics library developed
for the Genesis Engine. It can be used independently of
the engine and has no external runtime dependencies.

The library provides generic vectors, matrices, quaternions,
geometric transformations, and mathematical utilities for computer
graphics, game development, and general linear algebra.

## Features

### Vectors

| Type | Header |
| ---- | ------ |
| @ref genesis::math::Vector | `genesis/vectors/vector.hpp` |
| @ref genesis::math::Vector2 | `genesis/vectors/vector2.hpp` |
| @ref genesis::math::Vector3 | `genesis/vectors/vector3.hpp` |
| @ref genesis::math::Vector4 | `genesis/vectors/vector4.hpp` |
| @ref genesis::math::VectorLike | `genesis/vectors/vector_traits.hpp` |

The generic vector type is defined as:

\code{.cpp}
Vector<N, T>
\endcode

The dimension `N` must be 2, 3, or 4, and `T` must satisfy the
@ref genesis::math::Numeric concept. The component type defaults to `float`.
Named components (`x`, `y`, `z`, and `w`) are available
according to the vector dimension.

| Dimension | Float | Signed integer | Double |
| --------- | ----- | -------------- | ------ |
| 2 | `Vector2` | `Vector2i` | `Vector2d` |
| 3 | `Vector3` | `Vector3i` | `Vector3d` |
| 4 | `Vector4` | `Vector4i` | `Vector4d` |

Other supported numeric component types can be used directly
with the generic vector template.

Vectors support:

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

| Type | Header |
| ---- | ------ |
| @ref genesis::math::Matrix | `genesis/matrices/matrix.hpp` |
| @ref genesis::math::MatrixLayout | `genesis/matrices/matrix_layout.hpp` |

The generic matrix type is defined as:

\code{.cpp}
Matrix<Rows, Cols, T, Layout>
\endcode

Matrix dimensions, component types, and storage layouts
are determined at compile time.

Common matrix types are available through the following aliases:

- `Matrix2x2`
- `Matrix3x3`
- `Matrix4x4`

Matrices support:

- Default and variadic initialization.
- Checked and unchecked element access.
- Direct access to underlying storage.
- Row-major and column-major storage layouts.
- Identity matrix construction.
- Equality and strict equality.
- Matrix addition and subtraction.
- Scalar multiplication and division.
- Matrix multiplication.
- Matrix-vector multiplication.
- Transposition and in-place transposition.
- Trace computation.
- Determinant computation.
- Matrix inversion.
- Approximate equality across compatible storage layouts

### Matrix storage layouts

The matrix storage layout determines how elements are
arranged in memory.

| Layout | Description |
| ------ | ----------- |
| `MatrixLayout::RowMajor` | Elements are stored row by row |
| `MatrixLayout::ColumnMajor` | Elements are stored column by column |

Column-major is the default storage layout.

Matrix elements are initialized in row order regardless
of the selected storage layout.

Compatible matrices with different storage layouts can
participate in arithmetic operations.

### Matrix operation constraints

C++20 concepts and constraints enforce type and dimension
compatibility at compile time.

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

### Matrix algorithms

Determinants are computed using direct formulas for matrices
of dimensions 1, 2, and 3.

For larger matrices, the Bareiss algorithm is used.
Partial pivoting is applied when working with floating-point
component types.

Matrix inversion uses Gauss-Jordan elimination with
partial pivoting.

The `inverse()` method returns `std::optional<Matrix>`.
An empty optional indicates that a zero pivot was encountered
and the inversion could not be completed.

Floating-point computations are subject to rounding errors,
overflow, and underflow. Nearly singular matrices may produce
numerically inaccurate results.

Integer determinant computations are also subject to
the representable range of the component type.

### Compile-time evaluation

Matrix operations support constant evaluation where applicable.

C++20 concepts, constraints, and type traits are used to
enforce compatibility without requiring runtime type checks.

### Quaternions

| Type | Header |
| ---- | ------ |
| @ref genesis::math::Quaternion | `genesis/quaternions/quaternion.hpp` |

The generic quaternion type is defined as:

\code{.cpp}
Quaternion<T>
\endcode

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

#### Quaternion interpolation

- `lerp()` interpolates components directly without normalization.
- `nlerp()` applies shortest-path correction and normalizes the result.
- `slerp()` interpolates along the spherical path with constant angular
  velocity, falling back to normalized linear interpolation for nearly
  identical rotations.

The interpolation factor normally lies in the interval [0, 1].

### Geometric transformations

| Type | Header |
| ---- | ------ |
| @ref genesis::math::TrsComponents | `genesis/transformations/transformations.hpp` |
| @ref genesis::math::Handedness | `genesis/transformations/conventions.hpp` |
| @ref genesis::math::ClipDepthRange | `genesis/transformations/conventions.hpp` |

Geometric transformation functions operate on floating-point
vectors, quaternions, and homogeneous 4x4 matrices.

| Function | Description |
| -------- | ----------- |
| @ref genesis::math::translation | Translation matrix construction |
| @ref genesis::math::scaling | Scaling matrix construction |
| @ref genesis::math::rotation | Rotation matrix construction |
| @ref genesis::math::trs | TRS composition |
| @ref genesis::math::decompose_trs | TRS decomposition |
| @ref genesis::math::transform_point | Point transformation |
| @ref genesis::math::transform_direction | Direction transformation |
| @ref genesis::math::transform_normal | Surface normal transformation |
| @ref genesis::math::project_point | Homogeneous point projection |
| @ref genesis::math::look_at | View matrix construction |
| @ref genesis::math::perspective | Perspective projection |
| @ref genesis::math::orthographic | Orthographic projection |

All transformation functions support row-major and column-major
matrix storage.

#### TRS transformations

Translation, rotation, and scaling can be composed into a single
affine transformation:

\f[
M = TRS
\f]

GenesisMath uses column vectors. The rightmost transformation is
applied first:

\f[
p' = T(R(Sp))
\f]

The scaling factors may be positive, negative, or zero.
Zero scaling along any axis produces a singular transformation.

#### TRS decomposition

The `decompose_trs()` function attempts to recover the position,
orientation, and scale of an affine transformation.

The resulting components are stored in `TrsComponents<T>`.

Scaling factors are obtained from the lengths of the three
linear basis vectors. Dividing each basis vector by its length
produces the rotation basis.

The function returns `std::nullopt` when:

- The last row is not exactly (0, 0, 0, 1).
- A matrix component is non-finite.
- A computed scaling factor is zero or non-finite.
- The recovered rotation basis is not approximately orthonormal.

If the normalized basis represents a reflection, the sign is
assigned to the X scaling factor.

TRS decomposition is not unique. The recovered components may
differ from those originally used to construct the matrix,
while representing the same transformation.

#### Points and directions

Points and directions are distinguished by their homogeneous
coordinate.

A point is represented as:

\f[
p =
\begin{bmatrix}
x \\
y \\
z \\
1
\end{bmatrix}
\f]

A direction is represented as:

\f[
d =
\begin{bmatrix}
x \\
y \\
z \\
0
\end{bmatrix}
\f]

The zero homogeneous component prevents translation from
affecting direction vectors.

Neither `transform_point()` nor `transform_direction()`
performs homogeneous division.

#### Surface normals

A surface normal must remain perpendicular to the tangent
vectors of the transformed surface.

For a linear transformation A, the normal transformation is:

\f[
n' = (A^{-1})^T n
\f]

The `transform_normal()` function extracts the upper-left 3x3
block of the supplied matrix and applies its inverse transpose.

It returns `std::nullopt` when the linear block cannot be inverted.
The resulting vector is not normalized automatically.

#### View matrices

The `look_at()` function constructs a view matrix from a
camera position, a target position, and a reference up vector.

The resulting matrix maps world-space coordinates into
view-space coordinates.

| Handedness | Viewing direction |
| ---------- | ----------------- |
| `Handedness::RightHanded` | Negative Z axis |
| `Handedness::LeftHanded` | Positive Z axis |

Right-handed view matrices are used by default.

A zero-length viewing direction or a zero-length computed
right vector causes `std::domain_error` to be thrown.

#### Projection matrices

GenesisMath supports perspective and orthographic projections.

Both projection functions allow the handedness and normalized
depth range to be selected independently of the matrix
storage layout.

| Depth convention | Near plane | Far plane |
| ---------------- | ---------- | --------- |
| `ClipDepthRange::ZeroToOne` | 0 | 1 |
| `ClipDepthRange::NegativeOneToOne` | -1 | 1 |

The default depth convention is `ClipDepthRange::ZeroToOne`.

Perspective projection requires a vertical field of view
between zero and pi radians, a positive aspect ratio, and
positive near and far distances with near less than far.

Orthographic projection requires ordered horizontal,
vertical, and depth boundaries. Its near and far plane
parameters may be negative.

Both functions reject non-finite parameters and throw
`std::domain_error` for invalid arguments.

Projection matrices do not invert the vertical axis.

#### Homogeneous division

The `project_point()` function transforms a point and converts
the resulting homogeneous coordinates into Cartesian coordinates:

\f[
p' =
\begin{bmatrix}
x'/w' \\
y'/w' \\
z'/w'
\end{bmatrix}
\f]

The function returns `std::nullopt` when the resulting
homogeneous component is zero.

Clipping and viewport transformation are not performed.

#### Compile-time evaluation

The following transformation functions support constant
evaluation in C++20:

- `translation()`
- `scaling()`
- `rotation()`
- `trs()`
- `transform_point()`
- `transform_direction()`
- `transform_normal()`
- `project_point()`

TRS decomposition, view matrix construction, and projection
matrix construction are runtime operations.

### Approximate equality

GenesisMath provides the @ref genesis::math::approx_equal
utility for comparing floating-point values.

The comparison combines absolute and relative tolerances:

\f[
|a-b| \leq
\max(\epsilon_{abs},
\epsilon_{rel}\max(|a|, |b|))
\f]

The absolute tolerance is useful when comparing values
close to zero, while the relative tolerance accounts for
differences in magnitude.

Both tolerances default to eight times the machine epsilon
of the corresponding floating-point type.

The comparison follows these rules:

- Negative and non-finite tolerances are rejected.
- Exactly equal values are considered approximately equal
  when the tolerances are valid.
- NaN values are never considered equal.
- Infinities are equal only when they have the same sign.
- Finite values are compared using absolute and relative
  tolerances.
- Intermediate arithmetic avoids overflow.

Floating-point vectors, floating-point matrices, and quaternions
provide an `approx_equal()` member function that compares corresponding
components using the scalar comparison utility.

Matrix approximate equality supports compatible matrices
with different storage layouts and is available only for
floating-point component types.

The comparison supports constant evaluation in C++20.

The existing equality operators remain unchanged.

Results remain subject to floating-point rounding.
Default tolerances may not be suitable for every application.

### Bounds checking

Vector, matrix, and quaternion access operators enforce their index
preconditions in both Debug and Release configurations.

| Operation | Invalid index behavior |
| --------- | ---------------------- |
| Vector `operator[]` | Program termination |
| Matrix `operator()` | Program termination |
| Quaternion `operator[]` | Program termination |
| Vector `at()` | Throws `std::out_of_range` |
| Matrix `at()` | Throws `std::out_of_range` |
| Quaternion `at()` | Throws `std::out_of_range` |

The `at()` methods allow callers to handle invalid indices
through exception handling.

Valid indexed access supports constant evaluation.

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

## Examples

### Vector arithmetic

\code{.cpp}
#include <genesis/math.hpp>

using namespace genesis::math;

Vector3 a{1.0f, 0.0f, 0.0f};
Vector3 b{0.0f, 1.0f, 0.0f};

auto sum = a + b;
auto dot = a.dot(b);
auto cross = a.cross(b);
auto direction = sum.normalized();
\endcode

### Indexed vector access

\code{.cpp}
Vector3 vector{1, 2, 3};

vector[0] = 5.0f;

const Vector3& const_vector = vector;
float x = const_vector[0];

static_assert(Vector3::size() == 3);
\endcode

### Generic vector types

\code{.cpp}
constexpr Vector2i grid{3, 4};
constexpr Vector<2, unsigned int> cell{2, 5};

static_assert(grid.magnitude_squared() == 25.0);

const Vector2d direction = grid.normalized();
const Vector<3, long double> precise{1.0L, 2.0L, 3.0L};
\endcode

Integral vector geometry operations use `double` for their results.
Normalization of an integral vector returns a floating-point vector
without modifying the original vector.

### Matrix initialization

\code{.cpp}
#include <genesis/matrices/matrix.hpp>

using namespace genesis::math;

Matrix<2, 3> matrix{
    1, 2, 3,
    4, 5, 6
};

Matrix<3, 3, double, MatrixLayout::RowMajor> row_major;
\endcode

### Matrix multiplication

\code{.cpp}
const Matrix<2, 3> a{
    1, 2, 3,
    4, 5, 6
};

const Matrix<3, 2> b{
    1, 2,
    3, 4,
    5, 6
};

auto result = a * b;
\endcode

The resulting matrix has dimensions 2x2:

\f[
AB =
\begin{pmatrix}
22 & 28 \\
49 & 64
\end{pmatrix}
\f]

### Matrix-vector multiplication

\code{.cpp}
const Matrix4x4 translation{
    1, 0, 0, 5,
    0, 1, 0, 10,
    0, 0, 1, 15,
    0, 0, 0, 1
};

const Vector4 position{1, 2, 3, 1};

auto transformed = translation * position;

// transformed = {6, 12, 18, 1}
\endcode

### Transposition

\code{.cpp}
const Matrix<2, 3> matrix{
    1, 2, 3,
    4, 5, 6
};

auto transposed = matrix.transposed();
\endcode

The resulting matrix has dimensions 3x2:

\f[
A^T =
\begin{pmatrix}
1 & 4 \\
2 & 5 \\
3 & 6
\end{pmatrix}
\f]

Square matrices can also be transposed in-place using
`transpose()`.

### Trace and determinant

\code{.cpp}
constexpr Matrix2x2 matrix{
    1, 2,
    3, 4
};

static_assert(matrix.trace() == 5.0f);
static_assert(matrix.determinant() == -2.0f);
\endcode

The trace is the sum of the elements on the main diagonal:

\f[
\mathrm{tr}(A) = \sum_{i=0}^{n-1} A_{ii}
\f]

The determinant of a 2x2 matrix is:

\f[
\det(A) = A_{00}A_{11} - A_{01}A_{10}
\f]

### Matrix inversion

\code{.cpp}
const Matrix2x2 matrix{
    4, 7,
    2, 6
};

const auto inverse = matrix.inverse();

if (inverse.has_value()) {
    const Matrix2x2& inverted = inverse.value();

    auto identity = matrix * inverted;
}
\endcode

The inverse satisfies the following mathematical property:

\f[
AA^{-1} = A^{-1}A = I
\f]

Due to floating-point rounding errors, the computed
product may only approximate the identity matrix.

### Quaternion rotation

\code{.cpp}
#include <genesis/math.hpp>
#include <numbers>

using namespace genesis::math;

const auto rotation = Quaternion<float>::from_axis_angle(
    Vector3{0.0f, 0.0f, 1.0f},
    std::numbers::pi_v<float> / 2.0f
);

const Vector3 direction{1.0f, 0.0f, 0.0f};

const auto rotated = rotation.rotate(direction);
// Approximately {0, 1, 0}.
\endcode

A positive rotation of 90 degrees around the Z axis maps the
positive X direction to the positive Y direction.

### Quaternion and matrix conversion

\code{.cpp}
const auto rotation = Quaternion<double>::from_axis_angle(
    Vector3d{0.0, 1.0, 0.0},
    std::numbers::pi_v<double> / 2.0
);

const auto matrix3 = rotation.to_matrix3();
const auto matrix4 = rotation.to_matrix4<MatrixLayout::RowMajor>();

const auto recovered = Quaternion<double>::from_matrix3(matrix3);
const auto recovered4 = Quaternion<double>::from_matrix4(matrix4);

const Vector3d direction{0.0, 0.0, 1.0};
const auto rotated = matrix3 * direction;
\endcode

The recovered quaternion may differ in sign from the original,
while representing the same rotation. The two storage layouts
do not change the mathematical rotation.

### Quaternion interpolation

\code{.cpp}
const auto start = Quaternion<float>::identity();

const auto end = Quaternion<float>::from_axis_angle(
    Vector3{0.0f, 0.0f, 1.0f},
    std::numbers::pi_v<float> / 2.0f
);

const auto linear = start.lerp(end, 0.5f);
const auto normalized = start.nlerp(end, 0.5f);
const auto spherical = start.slerp(end, 0.5f);

// spherical represents a 45-degree rotation around Z.
\endcode

### Compile-time quaternion operations

\code{.cpp}
constexpr Quaternion<float> i{0, 1, 0, 0};
constexpr Quaternion<float> j{0, 0, 1, 0};

static_assert(i * j == Quaternion<float>{0, 0, 0, 1});
static_assert(i.magnitude_squared() == 1.0f);
static_assert(i * i.inverse() == Quaternion<float>::identity());
\endcode

Operations that depend on standard trigonometric or square root
functions do not support portable constant evaluation in C++20.

### TRS composition

\code{.cpp}
#include <genesis/math.hpp>
#include <numbers>

using namespace genesis::math;

const auto orientation = Quaternion<float>::from_axis_angle(
    Vector3{0, 0, 1},
    std::numbers::pi_v<float> / 2.0f
);

const auto matrix = trs(
    Vector3{5, 0, 0},
    orientation,
    Vector3{2, 2, 2}
);
\endcode

The resulting matrix applies uniform scaling, a rotation of
90 degrees around the Z axis, and a translation along the X axis.

### Transforming points and directions

\code{.cpp}
const auto point = transform_point(matrix, Vector3{1, 0, 0});
// Approximately {5, 2, 0}.

const auto direction = transform_direction(matrix, Vector3{1, 0, 0});
// Approximately {0, 2, 0}.
\endcode

Both vectors are affected by the linear transformation.
Only the point is affected by translation.

### TRS decomposition

\code{.cpp}
const auto components = decompose_trs(matrix);

if (components.has_value()) {
    const auto reconstructed = trs(
        components->position,
        components->orientation,
        components->scale
    );

    bool valid = reconstructed.approx_equal(matrix);
}
\endcode

The reconstructed transformation may differ from the original
matrix due to floating-point rounding.

### Normal transformation

\code{.cpp}
const auto matrix = scaling(Vector3{2, 4, 1});

const auto normal = transform_normal(
    matrix,
    Vector3{1, 1, 0}
);

if (normal.has_value()) {
    const auto transformed = normal.value();
    // {0.5, 0.25, 0}.
}
\endcode

The normal transformation applies the inverse scaling factors
in this example.

The result can be normalized before use in lighting calculations.

### View and projection matrices

\code{.cpp}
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

const auto view_projection = projection * view;

const auto projected = project_point(
    view_projection,
    Vector3{0, 0, 0}
);
\endcode

This example uses a right-handed coordinate system and a
normalized depth range of [0, 1].

### Explicit projection conventions

\code{.cpp}
const auto projection = perspective<
    MatrixLayout::RowMajor,
    Handedness::LeftHanded,
    ClipDepthRange::NegativeOneToOne
>(
    std::numbers::pi_v<float> / 2.0f,
    1.0f,
    1.0f,
    10.0f
);
\endcode

The resulting projection uses row-major storage, a left-handed
view space, and a normalized depth range of [-1, 1].

### Compile-time transformations

\code{.cpp}
constexpr auto model = trs(
    Vector3{5, 0, 0},
    Quaternion<float>::identity(),
    Vector3{2, 3, 4}
);

static_assert(
    transform_point(model, Vector3{1, 2, 3})
    == Vector3{7, 6, 12}
);
\endcode

### Approximate scalar comparison

\code{.cpp}
#include <genesis/utilities/approx_equal.hpp>

using namespace genesis::math;

constexpr bool equal = approx_equal(
    1.0f, 1.0000001f
);

static_assert(equal);
\endcode

### Approximate vector equality

\code{.cpp}
constexpr Vector3 a{1.0f, 2.0f, 3.0f};
constexpr Vector3 b{1.0f, 2.0f, 3.0000001f};

static_assert(a.approx_equal(b));
\endcode

### Approximate matrix equality

\code{.cpp}
const Matrix2x2 matrix{
    4, 7,
    2, 6
};

const auto inverse = matrix.inverse();

if (inverse.has_value()) {
    const auto product = matrix * inverse.value();

    bool valid = product.approx_equal(
        Matrix2x2::identity()
    );
}
\endcode

### Checked vector access

\code{.cpp}
Vector3 vector{1, 2, 3};

vector.at(0) = 5.0f;

try {
    vector.at(3);
} catch (const std::out_of_range& error) {
    // Handle the invalid index.
}
\endcode

### Compile-time vector operations

\code{.cpp}
constexpr Vector3 a{1, 2, 3};
constexpr Vector3 b{2, 4, 6};

static_assert(a + b == Vector3{3, 6, 9});
static_assert(a.dot(b) == 28.0f);
static_assert(a.magnitude_squared() == 14.0f);
static_assert(a.distance_squared(b) == 14.0f);
\endcode

Operations that depend on the standard square root function,
such as magnitude, distance, and normalization, do not
support portable constant evaluation in C++20.

## Tests

The test suite uses GoogleTest. Debug and Release presets
are provided in `CMakePresets.json`.

The test suite covers:

- Vector, matrix, and quaternion arithmetic.
- Integral and floating-point vector component types.
- Quaternion rotations, matrix conversions, and interpolation.
- Affine transformations and TRS decomposition.
- Point, direction, and normal transformations.
- View and projection matrix construction.
- Handedness and normalized depth conventions.
- Storage layout compatibility.
- Element access and const-correctness.
- Compile-time type constraints.
- Constant evaluation.
- Mathematical properties.
- Assertion and boundary behavior.

To build and run the tests:

\code{.sh}
cmake --workflow --preset debug
\endcode

For a Release build:

\code{.sh}
cmake --workflow --preset release
\endcode

Tests are disabled by default when configuring the library
without presets. They can be enabled through the
`GENESIS_MATH_BUILD_TESTS` CMake option.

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
- [x] Matrices
- [x] Generic vectors and numeric component types
- [x] Quaternions
- [x] Geometric transformations
- [ ] Additional mathematical utilities
- [ ] Performance benchmarks
- [ ] Performance optimization

The library is under development. The API may change
between releases.

## Source

[GitHub repository](https://github.com/JJ0o0/GenesisMath)
