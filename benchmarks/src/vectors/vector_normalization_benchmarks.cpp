#include <genesis/vectors/vector_traits.hpp>
#include <genesis/vectors/vector.hpp>

#include <vectors/vector_benchmark_registration.hpp>
#include <vectors/vector_benchmark_helpers.hpp>

#include <benchmark/benchmark.h>

#include <concepts>

using namespace genesis::math;
using namespace genesis::math::benchmarks;

template<VectorLike V>
static void BM_VectorNormalized(benchmark::State& state) {
    run_unary_vector_benchmark<V>(state, [](const V& a) { return a.normalized(); });
}

template<VectorLike V>
requires (std::floating_point<typename V::value_type>)
static void BM_VectorNormalize(benchmark::State& state) {
    auto original = make_vector<V>(1);
    
    for (auto _ : state) {
        benchmark::DoNotOptimize(original);

        auto a = original;
        a.normalize();
        benchmark::DoNotOptimize(a);
    }
}

GENESIS_BENCHMARK_REGISTER_VECTOR_TYPES(BM_VectorNormalized);

BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector2);
BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector2d);
BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector3);
BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector3d);
BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector4);
BENCHMARK_TEMPLATE(BM_VectorNormalize, Vector4d);