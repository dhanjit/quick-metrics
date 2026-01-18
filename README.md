# quick-metrics

A high-performance, header-only C++ metrics collection library designed for latency-sensitive applications.

## Overview

`quick-metrics` provides ultra-fast metrics collection with minimal overhead, targeting applications where every nanosecond matters. Built with a focus on simplicity and performance, it enables developers to instrument critical code paths without impacting performance.

## Key Features

- **Header-only**: No compilation required, just include and use
- **Low overhead**: Designed for < 100ns measurement overhead
- **Lock-free**: Thread-safe without traditional locking mechanisms
- **Type-safe**: Compile-time type checking for metric values
- **Zero-copy**: Efficient data structures minimize memory allocations
- **Flexible output**: Support for various output formats (CSV, JSON, binary)

## Design Goals

1. **Performance First**: Minimize impact on the instrumented code
2. **Simple API**: Easy to integrate and use
3. **Type Safety**: Catch errors at compile time
4. **Scalability**: Handle high-frequency metric updates
5. **Portability**: Standard C++ with minimal dependencies

## Quick Start

```cpp
#include "quick_metrics/metrics.hpp"

int main() {
    // Create a metrics collector
    quick_metrics::MetricsCollector collector;

    // Register a counter
    auto& requests = collector.counter("http_requests_total");

    // Record metrics
    requests.increment();

    // Export metrics
    collector.export_csv(std::cout);

    return 0;
}
```

## Requirements

- C++17 or later
- GCC 7+ / Clang 5+ / MSVC 2017+
- Google Test (for testing)
- Google Benchmark (for benchmarking)

## Building

This is a header-only library, so no build is required for basic usage. To build tests and benchmarks:

```bash
mkdir build && cd build
cmake ..
make
make test
```

## Project Structure

```
quick-metrics/
├── include/           # Header-only library
│   └── quick_metrics/ # Main library headers
├── test/              # Unit tests
├── benchmark/         # Performance benchmarks
├── examples/          # Example usage
└── docs/              # Documentation
```

## Performance

Target performance characteristics:
- Counter increment: < 50ns
- Gauge update: < 50ns
- Histogram record: < 100ns
- Timer record: < 100ns

## Status

🚧 **Work in Progress** - This library is under active development.

## License

MIT License - See LICENSE file for details

## Author

Dhanjit Das

## Contributing

Contributions welcome! Please read CONTRIBUTING.md for guidelines.
