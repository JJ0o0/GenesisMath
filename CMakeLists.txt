cmake_minimum_required(VERSION 3.25)
project(
    GenesisMath
    VERSION 0.9.0
    LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GENESIS_MATH_BUILD_TESTS "Build GenesisMath tests" OFF)
option(GENESIS_MATH_BUILD_DOCS "Build GenesisMath documentation" OFF)
option(GENESIS_MATH_BUILD_BENCHMARKS "Build GenesisMath benchmarks" OFF)

if(GENESIS_MATH_BUILD_TESTS AND NOT TARGET GTest::gtest_main)
    message(STATUS "Installing GoogleTest using FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        063de7e9578f82b369302001269680b4b1553359 # v1.18.0
    )

    if(WIN32)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    endif()
    
    FetchContent_MakeAvailable(googletest)
    message(STATUS "Installed GoogleTest using FetchContent")
endif()

if(GENESIS_MATH_BUILD_DOCS)
    find_package(Doxygen REQUIRED)

    configure_file("${CMAKE_CURRENT_SOURCE_DIR}/docs/Doxyfile.in" "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile" @ONLY)

    add_custom_target(docs
        COMMAND Doxygen::doxygen Doxyfile
        
        COMMAND ${CMAKE_COMMAND}
            "-DNAVTREE_FILE=${CMAKE_CURRENT_BINARY_DIR}/docs/html/navtree.js"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/docs/scripts/fix_navtree.cmake"

        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        COMMENT "Building Doxygen Documentation..."
        VERBATIM
    )
endif()

if (GENESIS_MATH_BUILD_BENCHMARKS AND NOT TARGET benchmark::benchmark_main)
    message(STATUS "Installing GoogleBenchmark using FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        192ef10025eb2c4cdd392bc502f0c852196baa48 # v1.9.5
    )
    
    set(BENCHMARK_ENABLE_TESTING OFF)
    set(BENCHMARK_ENABLE_INSTALL OFF)

    FetchContent_MakeAvailable(benchmark)
    message(STATUS "Installed GoogleBenchmark using FetchContent")
endif()

add_library(genesismath INTERFACE)
add_library(genesis::math ALIAS genesismath)
target_compile_features(genesismath INTERFACE cxx_std_20)
set_target_properties(genesismath PROPERTIES EXPORT_NAME math)

target_sources(genesismath PUBLIC
    FILE_SET HEADERS
        BASE_DIRS src
        FILES 
            "src/genesis/math.hpp"

            "src/genesis/vectors/detail/vector_storage.hpp"
            "src/genesis/vectors/vector_traits.hpp"
            "src/genesis/vectors/vector.hpp"
            "src/genesis/vectors/vector2.hpp"
            "src/genesis/vectors/vector3.hpp"
            "src/genesis/vectors/vector4.hpp"

            "src/genesis/matrices/matrix_layout.hpp"
            "src/genesis/matrices/matrix.hpp"

            "src/genesis/quaternions/quaternion.hpp"
            
            "src/genesis/transformations/transformations.hpp"
            "src/genesis/transformations/conventions.hpp"

            "src/genesis/concepts/numeric.hpp"

            "src/genesis/utilities/interpolation.hpp"
            "src/genesis/utilities/approx_equal.hpp"
            "src/genesis/utilities/constants.hpp"
            "src/genesis/utilities/geometry.hpp"
            "src/genesis/utilities/scalar.hpp"
            "src/genesis/utilities/angles.hpp"
)

install(TARGETS genesismath
    EXPORT GenesisMathTargets
    FILE_SET HEADERS
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT GenesisMathTargets
    FILE GenesisMathTargets.cmake
    NAMESPACE genesis::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GenesisMath
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/GenesisMathConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/GenesisMathConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GenesisMath
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/GenesisMathConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMinorVersion
    ARCH_INDEPENDENT
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/GenesisMathConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/GenesisMathConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/GenesisMath
)

if(GENESIS_MATH_BUILD_TESTS)
    message(STATUS "Building Tests")
    enable_testing()
    add_subdirectory(tests)
endif()

if(GENESIS_MATH_BUILD_BENCHMARKS)
    message(STATUS "Building Benchmarks")
    add_subdirectory(benchmarks)
endif()