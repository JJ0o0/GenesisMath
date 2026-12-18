#include <genesis/vectors/vector_traits.hpp>
#include <genesis/utilities/geometry.hpp>

#include <utilities/utility_benchmark_helpers.hpp>
#include <vectors/vector_benchmark_registration.hpp>
#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<VectorLike V>
static void BM_AngleBetween(benchmark::State& state) {
    auto [a, b] = make_vector_pair<V>();
    run_utility_benchmark(state, [](const V& a, const V& b) { return angle_between(a, b); }, a, b);
}

template<VectorLike V>
static void BM_Reflect(benchmark::State& state) {
    auto [a, b] = make_vector_pair<V>();
    run_utility_benchmark(state, [](const V& a, const V& b) { return reflect(a, b); }, a, b);
}

template<VectorLike V>
static void BM_Project(benchmark::State& state) {
    auto [a, b] = make_vector_pair<V>();
    run_utility_benchmark(state, [](const V& a, const V& b) { return project(a, b); }, a, b);
}

template<VectorLike V>
static void BM_Reject(benchmark::State& state) {
    auto [a, b] = make_vector_pair<V>();
    run_utility_benchmark(state, [](const V& a, const V& b) { return reject(a, b); }, a, b);
}

template<VectorLike V>
static void BM_Refract(benchmark::State& state) {
    using value_type = typename V::value_type;
    using real_type = typename V::real_type;

    V a {};
    a.x = value_type{1};
    a.y = value_type{-2};

    V b {};
    b.y = value_type{1};

    real_type eta = real_type{0.75};
    run_utility_benchmark(state, [](const V& a, const V& b, const real_type& eta) { return refract(a, b, eta); }, a, b, eta);
}

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_AngleBetween);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_Reflect);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_Project);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_Reject);
GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_Refract);