cmake_minimum_required(VERSION 3.14)
project(quick-metrics VERSION 0.1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -O3)
elseif(MSVC)
    add_compile_options(/W4 /O2)
endif()

# Header-only library
add_library(quick_metrics INTERFACE)
target_include_directories(quick_metrics INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(quick_metrics INTERFACE cxx_std_17)

# Enable testing
enable_testing()

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Google Benchmark
FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.8.3
)
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(benchmark)

# Tests
add_executable(quick_metrics_test
    test/test_counter.cpp
    test/test_gauge.cpp
    test/test_histogram.cpp
    test/test_timer.cpp
    test/test_collector.cpp
)
target_link_libraries(quick_metrics_test
    PRIVATE
    quick_metrics
    GTest::gtest_main
)

# Benchmarks
add_executable(quick_metrics_benchmark
    benchmark/benchmark_metrics.cpp
)
target_link_libraries(quick_metrics_benchmark
    PRIVATE
    quick_metrics
    benchmark::benchmark_main
)

# Examples
add_executable(simple_example examples/simple_example.cpp)
target_link_libraries(simple_example PRIVATE quick_metrics)

# Add tests to CTest
include(GoogleTest)
gtest_discover_tests(quick_metrics_test)

# Install
install(DIRECTORY include/ DESTINATION include)
