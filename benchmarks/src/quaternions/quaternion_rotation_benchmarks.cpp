#include <genesis/quaternions/quaternion.hpp>
#include <genesis/utilities/constants.hpp>
#include <genesis/vectors/vector.hpp>

#include <quaternions/quaternion_benchmark_registration.hpp>
#include <quaternions/quaternion_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<typename Q>
static void BM_QuaternionFromAxisAngle(benchmark::State& state) {
    using value_type = typename Q::value_type;

    Vector<3, value_type> axis { 1, 2, 3 };
    value_type angle = QUARTER_PI<value_type>;

    for (auto _ : state) {
        benchmark::DoNotOptimize(axis);
        benchmark::DoNotOptimize(angle);

        auto result = Q::from_axis_angle(axis, angle);
        benchmark::DoNotOptimize(result);
    }
}

template<typename Q>
static void BM_QuaternionRotate(benchmark::State& state) {
    using value_type = typename Q::value_type;

    auto quaternion = make_quaternion<Q>(1).normalized();
    Vector<3, value_type> vector { 4, 5, 6 };

    for (auto _ : state) {
        benchmark::DoNotOptimize(quaternion);
        benchmark::DoNotOptimize(vector);

        auto result = quaternion.rotate(vector);
        benchmark::DoNotOptimize(result);
    }
}

GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionFromAxisAngle);
GENESIS_BENCHMARK_REGISTER_QUATERNION_TYPES(BM_QuaternionRotate);