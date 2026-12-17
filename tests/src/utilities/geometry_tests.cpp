#include <genesis/utilities/approx_equal.hpp>
#include <genesis/utilities/geometry.hpp>
#include <genesis/vectors/vector.hpp>

#include <utilities/utilities_helpers.hpp>

#include <gtest/gtest.h>

#include <initializer_list>
#include <optional>
#include <numbers>
#include <limits>
#include <cmath>

using namespace genesis::math;
using namespace genesis::math::tests;

TEST(AngleBetweenTest, Float) { check_angles<float>(); }
TEST(AngleBetweenTest, Double) { check_angles<double>(); }
TEST(AngleBetweenTest, LongDouble) { check_angles<long double>(); }

TEST(AngleBetweenTest, IntegralPromotion) {
    using V = Vector<3, int>;
    const auto angle = angle_between(V{ 1, 0, 0 }, V{ 1, 1, 0 });
    ASSERT_TRUE(angle.has_value());
    EXPECT_TRUE(approx_equal(*angle, std::numbers::pi_v<double> / 4.0));
}

TEST(AngleBetweenTest, SymmetryAndScale) {
    using V = Vector<3, double>;
    const V a { 1, 2, 3 };
    const V b { -1, 2, 0 };
    const auto first = angle_between(a, b);
    const auto reversed = angle_between(b, a);
    const auto scaled = angle_between(a * 2.0, b * 3.0);
    ASSERT_TRUE(first && reversed && scaled);
    EXPECT_TRUE(approx_equal(*first, *reversed));
    EXPECT_TRUE(approx_equal(*first, *scaled));
}

TEST(AngleBetweenTest, FourDimensions) {
    using V = Vector<4, double>;
    const auto angle = angle_between(V{ 0, 0, 0, 3 }, V{ 0, 2, 0, 0 });
    ASSERT_TRUE(angle.has_value());
    EXPECT_TRUE(approx_equal(*angle, std::numbers::pi_v<double> / 2.0));
}

TEST(AngleBetweenTest, RejectsZeroVectors) {
    using V = Vector<3, float>;
    const V zero {};
    const V nonzero { 1, 2, 3 };
    EXPECT_FALSE(angle_between(zero, nonzero).has_value());
    EXPECT_FALSE(angle_between(nonzero, zero).has_value());
    EXPECT_FALSE(angle_between(zero, zero).has_value());
}

TEST(ReflectTest, UnitNormal) {
    using V = Vector<2, float>;
    expect_vector(reflect(V{ 1, -1 }, V{ 0, 1 }), V{ 1, 1 });
}

TEST(ReflectTest, NonUnitNormalAndOrientation) {
    using V = Vector<3, double>;
    const V incident { 1, -2, 3 };
    const V expected { 1, 2, 3 };
    expect_vector(reflect(incident, V{ 0, 5, 0 }), expected);
    expect_vector(reflect(incident, V{ 0, -5, 0 }), expected);
}

TEST(ReflectTest, ParallelAndPerpendicularToNormal) {
    using V = Vector<2, double>;
    expect_vector(reflect(V{ 0, -4 }, V{ 0, 2 }), V{ 0, 4 });
    expect_vector(reflect(V{ 3, 0 }, V{ 0, 2 }), V{ 3, 0 });
}

TEST(ReflectTest, PreservesMagnitude) {
    using V = Vector<3, double>;
    const V incident { 1, 2, 3 };
    const V normal { 2, -1, 4 };
    const auto result = reflect(incident, normal);
    ASSERT_TRUE(result.has_value());
    EXPECT_TRUE(approx_equal(result->magnitude(), incident.magnitude()));
    EXPECT_TRUE(approx_equal(result->dot(normal), -incident.dot(normal)));
}

TEST(ReflectTest, IntegralPromotion) {
    using V = Vector<2, int>;
    using R = Vector<2, double>;
    expect_vector(reflect(V{ 1, 0 }, V{ 1, 2 }), R{ 0.6, -0.8 });
}

TEST(ReflectTest, UnsignedPromotion) {
    using V = Vector<2, unsigned int>;
    using R = Vector<2, double>;
    expect_vector(reflect(V{ 2, 1 }, V{ 1, 0 }), R{ -2, 1 });
}

TEST(ReflectTest, ZeroIncidentAndInvalidNormal) {
    using V = Vector<3, float>;
    const V zero {};
    const V normal { 0, 1, 0 };
    expect_vector(reflect(zero, normal), zero);
    EXPECT_FALSE(reflect(normal, zero).has_value());
    EXPECT_FALSE(reflect(zero, zero).has_value());
}

TEST(ProjectTest, UnitAndNonUnitTarget) {
    using V = Vector<2, float>;
    const V vector { 3, 4 };
    const V expected { 3, 0 };
    expect_vector(project(vector, V{ 1, 0 }), expected);
    expect_vector(project(vector, V{ 2, 0 }), expected);
    expect_vector(project(vector, V{ -2, 0 }), expected);
}

TEST(ProjectTest, ObliqueTarget) {
    using V = Vector<3, double>;
    expect_vector(project(V{ 2, 4, 6 }, V{ 1, 1, 0 }), V{ 3, 3, 0 });
}

TEST(ProjectTest, ParallelAndOrthogonalVectors) {
    using V = Vector<2, double>;
    expect_vector(project(V{ 3, 0 }, V{ 2, 0 }), V{ 3, 0 });
    expect_vector(project(V{ 0, 3 }, V{ 2, 0 }), V{ 0, 0 });
}

TEST(ProjectTest, IntegralPromotion) {
    using V = Vector<3, int>;
    using R = Vector<3, double>;
    expect_vector(project(V{ 1, 0, 0 }, V{ 1, 1, 0 }), R{ 0.5, 0.5, 0 });
}

TEST(ProjectTest, ZeroSourceAndInvalidTarget) {
    using V = Vector<3, float>;
    const V zero {};
    const V target { 1, 0, 0 };
    expect_vector(project(zero, target), zero);
    EXPECT_FALSE(project(target, zero).has_value());
    EXPECT_FALSE(project(zero, zero).has_value());
}

TEST(RejectTest, AxisAlignedAndObliqueTargets) {
    using V = Vector<3, double>;
    expect_vector(reject(V{ 3, 4, 5 }, V{ 2, 0, 0 }), V{ 0, 4, 5 });
    expect_vector(reject(V{ 2, 4, 6 }, V{ 1, 1, 0 }), V{ -1, 1, 6 });
}

TEST(RejectTest, ProjectionDecomposition) {
    using V = Vector<3, double>;
    const V vector { 2, 4, 6 };
    const V onto { 1, 1, 0 };
    const auto p = project(vector, onto);
    const auto r = reject(vector, onto);
    ASSERT_TRUE(p && r);
    EXPECT_TRUE((*p + *r).approx_equal(vector));
    EXPECT_TRUE(approx_equal(r->dot(onto), 0.0));
}

TEST(RejectTest, ParallelAndOrthogonalVectors) {
    using V = Vector<2, double>;
    expect_vector(reject(V{ 3, 0 }, V{ 2, 0 }), V{ 0, 0 });
    expect_vector(reject(V{ 0, 3 }, V{ 2, 0 }), V{ 0, 3 });
}

TEST(RejectTest, IntegralPromotion) {
    using V = Vector<3, int>;
    using R = Vector<3, double>;
    expect_vector(reject(V{ 1, 0, 0 }, V{ 1, 1, 0 }), R{ 0.5, -0.5, 0 });
}

TEST(RejectTest, ZeroSourceAndInvalidTarget) {
    using V = Vector<3, float>;
    const V zero {};
    const V target { 1, 0, 0 };
    expect_vector(reject(zero, target), zero);
    EXPECT_FALSE(reject(target, zero).has_value());
    EXPECT_FALSE(reject(zero, zero).has_value());
}

TEST(GeometryTest, FourDimensions) {
    using V = Vector<4, long double>;
    const V vector { 1, 2, 3, 4 };
    const V target { 0, 0, 0, 2 };
    expect_vector(project(vector, target), V{ 0, 0, 0, 4 });
    expect_vector(reject(vector, target), V{ 1, 2, 3, 0 });
    expect_vector(reflect(vector, target), V{ 1, 2, 3, -4 });
}

TEST(RefractTest, Float) { check_refraction<float>(); }
TEST(RefractTest, Double) { check_refraction<double>(); }
TEST(RefractTest, LongDouble) { check_refraction<long double>(); }

TEST(RefractTest, NormalIncidence) {
    using V = Vector<3, double>;
    for (const double eta : { 0.5, 1.0, 1.5 }) {
        expect_vector(refract(V{ 0, -4, 0 }, V{ 0, 5, 0 }, eta), V{ 0, -1, 0 });
    }
}

TEST(RefractTest, EqualIndices) {
    using V = Vector<2, double>;
    expect_vector(refract(V{ 3, -4 }, V{ 0, 1 }, 1.0), V{ 0.6, -0.8 });
}

TEST(RefractTest, BendsAwayFromNormal) {
    using V = Vector<2, double>;
    // sin(theta1) = 0.6; eta = 1.5 yields sin(theta2) = 0.9.
    expect_vector(refract(V{ 3, -4 }, V{ 0, 1 }, 1.5), V{ 0.9, -std::sqrt(0.19) });
}

TEST(RefractTest, TotalInternalReflection) {
    using V = Vector<2, double>;
    EXPECT_FALSE(refract(V{ 4, -3 }, V{ 0, 1 }, 1.5).has_value());
}

TEST(RefractTest, GrazingIncidenceWithEqualIndices) {
    using V = Vector<2, double>;
    expect_vector(refract(V{ 1, 0 }, V{ 0, 1 }, 1.0), V{ 1, 0 });
}

TEST(RefractTest, PositiveScalingDoesNotChangeDirection) {
    using V = Vector<3, double>;
    const V i { 3, -4, 0 };
    const V n { 0, 1, 0 };
    const auto expected = refract(i, n, 0.5);
    ASSERT_TRUE(expected.has_value());
    expect_vector(refract(i * 4.0, n * 8.0, 0.5), *expected);
}

TEST(RefractTest, IntegralPromotion) {
    using V = Vector<3, int>;
    using R = Vector<3, double>;
    expect_vector(refract(V{ 3, -4, 0 }, V{ 0, 2, 0 }, 0.5), R{ 0.3, -std::sqrt(0.91), 0 });
}

TEST(RefractTest, FourDimensions) {
    using V = Vector<4, double>;
    expect_vector(refract(V{ 3, 0, 0, -4 }, V{ 0, 0, 0, 1 }, 0.5), V{ 0.3, 0, 0, -std::sqrt(0.91) });
}

TEST(RefractTest, RejectsZeroVectors) {
    using V = Vector<3, double>;
    const V zero {};
    EXPECT_FALSE(refract(zero, V{ 0, 1, 0 }, 1.0).has_value());
    EXPECT_FALSE(refract(V{ 0, -1, 0 }, zero, 1.0).has_value());
    EXPECT_FALSE(refract(zero, zero, 1.0).has_value());
}

TEST(RefractTest, RejectsIncorrectlyOrientedNormal) {
    using V = Vector<2, double>;
    EXPECT_FALSE(refract(V{ 0, -1 }, V{ 0, -1 }, 0.5).has_value());
}

TEST(RefractTest, RejectsInvalidEta) {
    using V = Vector<2, double>;
    const V incident { 0, -1 };
    const V normal { 0, 1 };
    constexpr double inf = std::numeric_limits<double>::infinity();
    constexpr double nan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_FALSE(refract(incident, normal, 0.0).has_value());
    EXPECT_FALSE(refract(incident, normal, -1.0).has_value());
    EXPECT_FALSE(refract(incident, normal, inf).has_value());
    EXPECT_FALSE(refract(incident, normal, nan).has_value());
}

TEST(RefractTest, RejectsNonFiniteVectors) {
    using V = Vector<2, double>;
    constexpr double inf = std::numeric_limits<double>::infinity();
    constexpr double nan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_FALSE(refract(V{ inf, -1 }, V{ 0, 1 }, 0.5).has_value());
    EXPECT_FALSE(refract(V{ 0, -1 }, V{ nan, 1 }, 0.5).has_value());
}
