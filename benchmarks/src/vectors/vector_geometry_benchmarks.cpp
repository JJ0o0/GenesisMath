#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector.hpp>

#include <vectors/vector_benchmark_registration.hpp>
#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<VectorLike V>
static void BM_VectorDot(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a.dot(b); });
}

template<VectorLike V>
static void BM_VectorDistanceSquared(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a.distance_squared(b); });
}

template<VectorLike V>
static void BM_VectorDistance(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a.distance(b); });
}

template<VectorLike V>
requires (V::size() == 3)
static void BM_VectorCross(benchmark::State& state) {
    run_binary_vector_benchmark<V>(state, [](const V& a, const V& b) { return a.cross(b); });
}

template<VectorLike V>
static void BM_VectorMagnitudeSquared(benchmark::State& state) {
    run_unary_vector_benchmark<V>(state, [](const V& a) { return a.magnitude_squared(); });
}

template<VectorLike V>
static void BM_VectorMagnitude(benchmark::State& state) {
    run_unary_vector_benchmark<V>(state, [](const V& a) { return a.magnitude(); });
}

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorDot);

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorDistanceSquared);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorDistance);

BENCHMARK_TEMPLATE(BM_VectorCross, Vector3);
BENCHMARK_TEMPLATE(BM_VectorCross, Vector3d);
BENCHMARK_TEMPLATE(BM_VectorCross, Vector3i);

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorMagnitudeSquared);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorMagnitude);