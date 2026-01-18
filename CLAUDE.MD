# CLAUDE.MD - Project Documentation for Claude AI

## Project Overview

**quick-metrics** is a high-performance, header-only C++ metrics collection library designed for latency-sensitive applications. This document provides context for AI assistants working on this codebase.

## Architecture

### Design Principles

1. **Header-Only**: The entire library is contained in header files for easy integration
2. **Lock-Free**: Uses atomic operations for thread-safe metrics without traditional locks
3. **Zero-Copy**: Minimizes memory allocations and data copying
4. **Type-Safe**: Leverages C++ templates and strong typing
5. **Minimal Overhead**: Target < 100ns per metric operation

### Core Components

#### 1. Metric Types (`include/quick_metrics/metrics.hpp`)

- **Counter**: Monotonically increasing metric (e.g., request count)
  - Thread-safe via `std::atomic<uint64_t>`
  - Operations: `increment()`, `value()`, `reset()`

- **Gauge**: Value that can increase or decrease (e.g., memory usage)
  - Thread-safe via `std::atomic<int64_t>`
  - Operations: `set()`, `increment()`, `decrement()`, `value()`

- **Histogram**: Tracks distribution of values (e.g., request sizes)
  - Stores count, sum, min, max
  - Computes mean on demand
  - Lock-free min/max updates via CAS loops

- **Timer**: Specialized histogram for duration measurements
  - Uses `std::chrono::high_resolution_clock`
  - Provides RAII-style `ScopedTimer` for automatic timing
  - Stores durations in nanoseconds

#### 2. MetricsCollector

Central registry for all metrics:
- Lazy metric creation with `get_or_create<T>()`
- Thread-safe access via `std::shared_mutex`
- Export formats: CSV, JSON
- Operations: `counter()`, `gauge()`, `histogram()`, `timer()`, `reset_all()`, `list_metrics()`

### Thread Safety

- **Metrics**: Lock-free using atomic operations
- **Collector**: Uses `std::shared_mutex` for read-write locking
  - Multiple readers can access simultaneously
  - Single writer for metric creation
- **Histogram min/max**: Compare-and-swap (CAS) loops for lock-free updates

## Project Structure

```
quick-metrics/
├── .github/
│   └── workflows/
│       ├── ci.yml               # CI/CD for tests
│       └── benchmarks.yml       # Automated benchmarking
├── include/
│   └── quick_metrics/
│       └── metrics.hpp          # Main header-only library
├── test/
│   ├── test_counter.cpp         # Counter unit tests
│   ├── test_gauge.cpp           # Gauge unit tests
│   ├── test_histogram.cpp       # Histogram unit tests
│   ├── test_timer.cpp           # Timer unit tests
│   └── test_collector.cpp       # MetricsCollector tests
├── benchmark/
│   └── benchmark_metrics.cpp    # Performance benchmarks
├── examples/
│   └── simple_example.cpp       # Usage example
├── scripts/
│   ├── update_readme_benchmarks.py    # README updater
│   └── generate_benchmark_page.py     # HTML generator
├── docs/
│   └── BENCHMARKS.md            # Benchmark documentation
├── CMakeLists.txt              # Build configuration
├── README.md                   # User documentation
├── CLAUDE.MD                   # AI assistant documentation
├── PLAN.md                     # Development roadmap
└── CONTRIBUTING.md             # Contribution guidelines
```

## Testing

### Unit Tests
- Framework: Google Test
- Coverage: All metric types and collector operations
- Thread safety tests: Multi-threaded concurrent access
- Run: `make test` or `ctest`
- Automated via GitHub Actions on every push/PR

### Benchmarks
- Framework: Google Benchmark
- Target: < 100ns per operation
- Run: `./build/quick_metrics_benchmark`

### Automated Performance Monitoring
- **GitHub Actions CI/CD**: Runs on every push to main
- **Automatic README Updates**: Benchmark results dynamically updated in README.md
- **PR Comments**: Performance results posted on pull requests
- **Historical Tracking**: Results stored on gh-pages branch
- **Visualization**: HTML dashboard generated for GitHub Pages
- **Scripts**:
  - `scripts/update_readme_benchmarks.py`: Parses results and updates README
  - `scripts/generate_benchmark_page.py`: Creates HTML visualization
- **Documentation**: See `docs/BENCHMARKS.md` for detailed information

## Building

```bash
mkdir build && cd build
cmake ..
make
make test
```

## Common Development Tasks

### Adding a New Metric Type

1. Inherit from `Metric` base class
2. Implement pure virtual methods: `reset()`, `to_string()`
3. Ensure thread-safety (use atomics or locks)
4. Add accessor method to `MetricsCollector`
5. Write unit tests in `test/test_<metric>.cpp`
6. Add benchmark in `benchmark/benchmark_metrics.cpp`

### Optimizing Performance

- Profile with benchmarks first
- Consider:
  - Memory layout (cache-line alignment)
  - Atomic operation ordering (relaxed vs acquire/release)
  - Contention (reduce shared state)
  - Branch prediction (likely/unlikely macros)

### Adding Export Formats

1. Add method to `MetricsCollector` (e.g., `export_prometheus()`)
2. Iterate over metrics with `std::shared_lock`
3. Format according to specification
4. Write tests for output format

## Related Projects

- **qlog** (https://github.com/dhanjit/qlog): High-performance C++ logging framework
  - Similar design philosophy: header-only, < 100ns overhead
  - Complementary: qlog for logging, quick-metrics for metrics
  - Both target latency-sensitive applications

## Dependencies

- **Build-time**:
  - CMake 3.14+
  - C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)

- **Test-time** (fetched automatically):
  - Google Test 1.14.0
  - Google Benchmark 1.8.3

## Performance Targets

| Operation | Target | Notes |
|-----------|--------|-------|
| Counter increment | < 50ns | Single atomic add |
| Gauge set/inc/dec | < 50ns | Single atomic op |
| Histogram observe | < 100ns | Multiple atomic ops for min/max |
| Timer observe | < 100ns | Histogram + duration cast |
| Collector access (cached) | < 20ns | Shared lock + map lookup |
| Collector access (new) | < 500ns | Unique lock + allocation |

## Future Development

See `PLAN.md` for detailed roadmap. Key areas:
1. Advanced histogram implementations (HDR histogram)
2. Prometheus-compatible output format
3. Percentile calculations
4. Metric labels/tags
5. Memory-mapped persistence
6. Integration with observability platforms

## Code Style

- Follow Google C++ Style Guide
- Use `clang-format` for consistency
- Naming: `snake_case` for functions/variables, `PascalCase` for classes
- Comments: Focus on "why", not "what"
- Keep headers minimal and focused

## Contributing

1. Write tests first (TDD encouraged)
2. Benchmark performance-critical changes
3. Update documentation
4. Keep commits atomic and well-described
5. No breaking API changes without discussion

## Questions?

This is a learning project focusing on:
- High-performance C++ techniques
- Lock-free programming
- API design for metrics collection
- Modern C++ best practices (C++17)

When working on this project, prioritize:
1. Performance
2. Correctness (thread-safety)
3. Simplicity
4. Usability

---

**Last Updated**: 2026-01-18
**Status**: Initial implementation complete, testing and optimization phase
**Contact**: Dhanjit Das
