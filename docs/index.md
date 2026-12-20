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

Version 1.0.0 marks the first stable release of GenesisMath,
with a stabilized public API and a completed initial development
roadmap.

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
of orders one, two, three, and four.

The specialized 4x4 implementation uses complementary
2x2 minors, eliminating iterative elimination, divisions,
and pivot selection.

For matrices of order five and above, the Bareiss algorithm
is used. Partial pivoting is applied when working with
floating-point component types.

Matrix multiplication selects a layout-aware loop ordering
at compile time to improve contiguous memory access while
preserving the mathematical multiplication operation.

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

Since v0.8.0, TRS composition is implemented through direct
matrix construction rather than two general matrix
multiplications.

The rotation basis columns are multiplied by their respective
scaling factors, and the translation is assigned directly
to the final column.

Non-finite input components are not explicitly handled.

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

### Mathematical utilities

| Header | Description |
| ------ | ----------- |
| `genesis/utilities/constants.hpp` | Mathematical constants and angular conversion factors |
| `genesis/utilities/angles.hpp` | Angular conversion and normalization |
| `genesis/utilities/interpolation.hpp` | Scalar interpolation and range mapping |
| `genesis/utilities/scalar.hpp` | Scalar mathematical operations |
| `genesis/utilities/geometry.hpp` | Vector geometry operations |

#### Mathematical constants

Constants are defined as variable templates constrained to
floating-point types. The default component type is `float`.

| Constant | Description |
| -------- | ----------- |
| @ref genesis::math::PI | Pi |
| @ref genesis::math::TWO_PI | Twice pi |
| @ref genesis::math::HALF_PI | Half of pi |
| @ref genesis::math::QUARTER_PI | One quarter of pi |
| @ref genesis::math::INV_PI | Reciprocal of pi |
| @ref genesis::math::INV_TWO_PI | Reciprocal of twice pi |
| @ref genesis::math::DEG_TO_RAD | Degrees-to-radians conversion factor |
| @ref genesis::math::RAD_TO_DEG | Radians-to-degrees conversion factor |
| @ref genesis::math::E | Euler's number |
| @ref genesis::math::SQRT_TWO | Positive square root of two |

The constants are available at compile time. Fundamental values
are obtained from the C++20 standard library's mathematical constants.

#### Angular utilities

| Function | Description |
| -------- | ----------- |
| @ref genesis::math::degrees_to_radians | Converts an angle to radians |
| @ref genesis::math::radians_to_degrees | Converts an angle to degrees |
| @ref genesis::math::wrap_angle | Removes complete revolutions from an angle |

Angular conversion does not restrict the input to a single revolution.

The `wrap_angle()` function returns an equivalent angle within
the half-open interval:

\f[
[-\pi,\pi)
\f]

Positive pi is mapped to negative pi.

#### Scalar interpolation

| Function | Description |
| -------- | ----------- |
| @ref genesis::math::inverse_lerp | Computes an interpolation factor |
| @ref genesis::math::remap | Maps a value between intervals |
| @ref genesis::math::smoothstep | Computes a cubic interpolation factor |
| @ref genesis::math::smootherstep | Computes a quintic interpolation factor |
| @ref genesis::math::saturate | Clamps a value to [0, 1] |

Inverse linear interpolation computes:

\f[
t = \frac{x-a}{b-a}
\f]

When the source endpoints are equal, zero is returned.
Range mapping uses inverse interpolation followed by linear
interpolation over the destination interval.

Neither `inverse_lerp()` nor `remap()` clamps the interpolation
factor, allowing values outside the source interval.

When the source endpoints of `remap()` are equal, the first
destination endpoint is returned.

The `smoothstep()` function uses the cubic polynomial:

\f[
f(t)=3t^2-2t^3
\f]

Its first derivative is zero at both endpoints.

The `smootherstep()` function uses the quintic polynomial:

\f[
f(t)=6t^5-15t^4+10t^3
\f]

Both its first and second derivatives are zero at the endpoints.

For both functions, the interpolation factor is normalized
and clamped before evaluating the polynomial. Reversed
intervals are supported.

#### Vector geometry

| Function | Description |
| -------- | ----------- |
| @ref genesis::math::angle_between | Unsigned angle between two vectors |
| @ref genesis::math::reflect | Reflection across a surface |
| @ref genesis::math::project | Orthogonal vector projection |
| @ref genesis::math::reject | Orthogonal vector rejection |
| @ref genesis::math::refract | Refraction through a surface |

All vector geometry utilities support dimensions 2, 3, and 4.

Integral component types are promoted to `double`. Floating-point
component types are preserved.

The angle between two vectors is expressed in radians:

\f[
\theta = \arccos\left(
    \frac{\vec{a}\cdot\vec{b}}
         {\|\vec{a}\|\|\vec{b}\|}
\right)
\f]

The result is within the interval [0, π]. Zero-length vectors
do not define an angle.

Projection and rejection decompose a vector into parallel and
perpendicular components relative to a reference direction:

\f[
\vec{a} =
\mathrm{proj}_{\vec{b}}\vec{a} +
\mathrm{rej}_{\vec{b}}\vec{a}
\f]

Reflection reverses the component parallel to the surface normal
while preserving the perpendicular component. The normal does
not need to have unit magnitude.

Refraction follows Snell's law. The supplied ratio must correspond
to the refractive index of the incident medium divided by that of
the transmitted medium:

\f[
\eta = \frac{n_1}{n_2}
\f]

The incident vector and the surface normal are normalized internally.
The normal must point towards the incident medium.

Undefined geometric results are represented by `std::nullopt`.
Refraction also returns `std::nullopt` for invalid refractive
index ratios, incorrectly oriented normals, and total internal
reflection.

#### Compile-time evaluation

The following utilities support constant evaluation in C++20:

- Mathematical constants.
- `degrees_to_radians()`.
- `radians_to_degrees()`.
- `inverse_lerp()`.
- `remap()`.
- `smoothstep()`.
- `smootherstep()`.
- `saturate()`.
- `reflect()`.
- `project()`.
- `reject()`.

Angle wrapping, angle computation, and refraction depend on
standard mathematical functions that do not support portable
constant evaluation in C++20.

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

### CMake integration

GenesisMath supports both subdirectory integration and
installed package integration through the `genesis::math`
CMake target.

#### Subdirectory integration

GenesisMath can be included as a CMake subproject:

\code{.cmake}
add_subdirectory(GenesisMath)
target_link_libraries(my_target PRIVATE genesis::math)
\endcode

#### Installation

The dedicated installation workflow configures and installs
GenesisMath without building tests, benchmarks, or documentation.

\code{.sh}
cmake --workflow --preset install
\endcode

The workflow requires Ninja and installs the library into
`build/install-prefix/`.

The installation includes:

- Public headers and their required implementation headers.
- Exported CMake targets.
- Package configuration and version compatibility files.

A custom installation prefix can also be specified:

\code{.sh}
cmake --install build/install --prefix "/path/to/install"
\endcode

#### Installed package integration

\code{.cmake}
find_package(GenesisMath 1.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE genesis::math)
\endcode

For non-standard installation locations, provide the package
prefix through the `CMAKE_PREFIX_PATH` variable:

\code{.sh}
cmake -S . -B build \
    -DCMAKE_PREFIX_PATH="/path/to/install"
\endcode

The imported target automatically propagates the required
include directories and C++20 compilation requirement.

Installed packages are relocatable and architecture-independent,
as GenesisMath does not distribute precompiled binaries.

#### Version compatibility

Starting with v1.0.0, GenesisMath uses the `SameMajorVersion`
CMake package compatibility policy.

The installed version must be equal to or newer than the
requested version, with a matching major version.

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

### Angular conversion

\code{.cpp}
constexpr float angle = degrees_to_radians(90.0f);

static_assert(approx_equal(angle, HALF_PI<float>));

const auto wrapped = wrap_angle(PI<float> * 1.5f);
// Approximately -HALF_PI<float>.
\endcode

### Scalar interpolation

\code{.cpp}
constexpr float factor = inverse_lerp(20.0f, 60.0f, 30.0f);
static_assert(factor == 0.25f);

constexpr float mapped = remap(
    30.0f, 20.0f, 60.0f, 0.0f, 100.0f
);

static_assert(mapped == 25.0f);

constexpr float smooth = smoothstep(0.0f, 1.0f, 0.25f);
constexpr float smoother = smootherstep(0.0f, 1.0f, 0.25f);
\endcode

### Scalar saturation

\code{.cpp}
static_assert(saturate(-1.0f) == 0.0f);
static_assert(saturate(0.5f) == 0.5f);
static_assert(saturate(2.0f) == 1.0f);
\endcode

### Vector reflection

\code{.cpp}
const Vector3 incident{1, -2, 0};
const Vector3 normal{0, 1, 0};

const auto reflected = reflect(incident, normal);

if (reflected.has_value()) {
    const auto result = reflected.value();
    // {1, 2, 0}
}
\endcode

### Vector projection and rejection

\code{.cpp}
const Vector2i vector{1, 0};
const Vector2i onto{1, 1};

const auto projected = project(vector, onto);
const auto rejected = reject(vector, onto);
\endcode

The projected vector is (0.5, 0.5), while the rejected
vector is (0.5, -0.5).

Both results contain vectors with double-precision components,
despite the integral input types.

### Vector refraction

\code{.cpp}
const Vector3 incident{3, -4, 0};
const Vector3 normal{0, 1, 0};

const auto transmitted = refract(incident, normal, 0.5f);

if (transmitted.has_value()) {
    const auto direction = transmitted.value();
    // Approximately {0.3, -0.953939, 0}.
}
\endcode

The result represents a unit direction rather than preserving
the magnitude of the incident vector.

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
- Mathematical constants and angular conversions.
- Angle wrapping and interval boundaries.
- Scalar interpolation and range mapping.
- Vector reflection, projection, and rejection.
- Refraction and total internal reflection.
- Storage layout compatibility.
- Numeric promotion in geometric utilities.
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

## Performance benchmarks

GenesisMath provides a dedicated performance benchmark suite
using Google Benchmark.

The benchmark infrastructure is independent of the unit test
suite and the public mathematical API. Its purpose is to
measure operation costs, identify optimization opportunities,
and detect performance regressions between revisions.

### Benchmark coverage

| Module | Operations | Benchmark instances |
| ------ | ---------- | ------------------- |
| Vectors | 14 | 117 |
| Matrices | 12 | 210 |
| Quaternions | 22 | 52 |
| Geometric transformations | 12 | 76 |
| Mathematical utilities | 14 | 63 |
| **Total** | **74** | **518** |

The vector benchmarks cover arithmetic, scalar operations,
geometric operations, and normalization across dimensions
2, 3, and 4.

The matrix benchmarks cover arithmetic, matrix multiplication,
matrix-vector multiplication, transposition, trace,
determinant, and inversion.

The quaternion benchmarks cover arithmetic, geometric
operations, rotations, normalization, interpolation,
and matrix conversions.

The transformation benchmarks cover matrix construction,
TRS composition and decomposition, point transformations,
direction transformations, normal transformations, view
matrices, and projection matrices.

The mathematical utility benchmarks cover angular conversions,
angle wrapping, scalar interpolation, saturation,
approximate equality, and vector geometry.

Supported component types, dimensions, storage layouts,
handedness conventions, and clip depth ranges are registered
according to the constraints of each operation.

### Benchmark infrastructure

Benchmark implementations are organized by mathematical
module under the `benchmarks` directory.

Reusable benchmark helpers provide deterministic input
construction and measurement loops. Registration macros
define the supported combinations of template parameters.

The mathematical utility benchmarks use a variadic helper
that supports operations with different argument counts
and types.

The infrastructure uses `benchmark::DoNotOptimize()` to
reduce unwanted compiler elimination of benchmark inputs
and results.

Input values are initialized outside the measurement loop
where applicable, reducing setup overhead.

### Building benchmarks

Benchmarks are disabled by default when configuring
GenesisMath without presets.

They can be enabled using the
`GENESIS_MATH_BUILD_BENCHMARKS` CMake option.

The dedicated `benchmarks` workflow configures a Release
build and builds the `GenesisMathBenchmarks` executable.

\code{.sh}
cmake --workflow --preset benchmarks
\endcode

Google Benchmark is retrieved through CMake FetchContent
when the required benchmark target is not already available.

The dependency is only required when building benchmarks.

### Running benchmarks

On Linux and macOS, run the benchmark executable from
the repository root:

\code{.sh}
./build/benchmarks/benchmarks/GenesisMathBenchmarks
\endcode

On Windows, use the corresponding `.exe` executable.

To list registered benchmark instances:

\code{.sh}
./build/benchmarks/benchmarks/GenesisMathBenchmarks --benchmark_list_tests
\endcode

Operation families can be selected using regular expression
filters:

\code{.sh}
./build/benchmarks/benchmarks/GenesisMathBenchmarks \
    --benchmark_filter=BM_MatrixMultiplication
\endcode

### Generating a performance baseline

A performance baseline records benchmark results before
optimization changes are introduced.

Generate a baseline using repeated measurements and JSON
output:

\code{.sh}
./build/benchmarks/benchmarks/GenesisMathBenchmarks \
    --benchmark_min_time=0.1s \
    --benchmark_repetitions=5 \
    --benchmark_out=build/benchmarks/baseline.json \
    --benchmark_out_format=json
\endcode

The generated report contains individual measurements and
aggregate statistics, including mean, median, standard
deviation, and coefficient of variation.

A baseline can be compared against later benchmark runs
to identify performance improvements and regressions.

### Initial performance baseline

The initial benchmark baseline for the v0.7.0 development
cycle was collected on December 18, 2026.

| Configuration | Value |
| ------------- | ----- |
| Source revision | `cd4e807` |
| Processor | AMD Ryzen 3 3200G |
| Operating system | Linux |
| Build configuration | Release |
| Google Benchmark | 1.9.5 |
| Benchmark instances | 500 |
| Repetitions per instance | 5 |
| Individual measurements | 2500 |
| CPU frequency scaling | Enabled |

The following measurements represent median CPU time
for selected benchmark instances.

| Operation | Configuration | CPU time |
| --------- | ------------- | -------- |
| Matrix multiplication | 4x4 float, ColumnMajor | 9.44 ns |
| Matrix multiplication | 4x4 float, RowMajor | 5.41 ns |
| Matrix inversion | 4x4 double, RowMajor | 69.89 ns |
| Matrix determinant | 4x4 int, RowMajor | 61.58 ns |
| Matrix scalar division | 4x4 int, RowMajor | 59.13 ns |
| TRS decomposition | float, RowMajor | 59.92 ns |
| Normal transformation | float, ColumnMajor | 45.95 ns |
| Quaternion SLERP | double | 41.03 ns |
| Refraction | Vector4i | 45.03 ns |

Of the 500 benchmark instances, 491 exhibited a CPU time
coefficient of variation below 1%. All instances exhibited
a coefficient of variation below 2% in this run.

These measurements describe a specific hardware and software
environment. They are illustrative baseline results rather
than guaranteed execution times on other systems. The exact
compiler version and effective compiler flags were not
recorded in the initial JSON report.

### Performance improvements in v0.8.0

The v0.8.0 development cycle focused on targeted performance
optimizations, numerical validation, and regression analysis.

The complete benchmark suite contains 518 configurations,
including all 500 configurations from the original baseline.

| Classification | Comparable benchmark instances |
| -------------- | ------------------------------ |
| Improvement of at least 5% | 23 |
| Absolute performance variation below 5% | 461 |
| Regression of at least 5% | 16 |
| Total | 500 |

The primary optimizations introduced in v0.8.0 include:

- Layout-aware matrix multiplication.
- Specialized 4x4 determinant computation.
- Direct TRS matrix composition.
- Reuse of squared magnitudes in view matrix construction.
- Elimination of redundant validation in TRS decomposition.
- Trigonometric simplification of quaternion SLERP.

| Operation | Largest measured speedup |
| --------- | ------------------------ |
| Matrix determinant | 7.97x |
| TRS composition | 3.58x |
| Matrix multiplication | 1.74x |
| Quaternion SLERP | 1.44x |
| View matrix construction | 1.16x |

These results were obtained using the complete benchmark
suite on the same benchmark hardware.

The 5% classification threshold is descriptive and does
not represent a statistical significance test.

The complete experimental history, numerical limitations,
measurement methodology, and observed regressions are
documented in the
[Performance Report](https://github.com/JJ0o0/GenesisMath/blob/main/benchmarks/PERFORMANCE.md).

### Performance measurement guidelines

To obtain comparable benchmark results:

- Use the same hardware and operating system configuration.
- Record the source revision, compiler version, and compiler flags.
- Use Release builds with equivalent optimization settings.
- Keep benchmark inputs consistent between revisions.
- Minimize background CPU activity.
- Maintain comparable processor frequency and temperature conditions.
- Perform multiple repetitions and examine aggregate statistics.
- Investigate unexpected results before drawing conclusions.

Microbenchmark timings can be affected by compiler
optimizations, instruction-level parallelism, vectorization,
memory access patterns, and benchmark loop overhead.

Benchmark results should not be interpreted as isolated
instruction latency or as direct measurements of application
or rendering performance.

Performance optimizations must preserve the mathematical
behavior and numerical guarantees of the public API.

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

All initial development milestones were completed with v1.0.0.

Future development will focus on maintenance, backward-compatible
improvements, and the needs of Genesis Engine.

## Source

[GitHub repository](https://github.com/JJ0o0/GenesisMath)
