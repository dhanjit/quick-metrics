# Contributing to quick-metrics

Thank you for your interest in contributing to quick-metrics! This document provides guidelines for contributing to the project.

## Getting Started

1. Fork the repository
2. Clone your fork: `git clone https://github.com/YOUR_USERNAME/quick-metrics.git`
3. Create a feature branch: `git checkout -b feature/my-feature`
4. Make your changes
5. Run tests: `make test`
6. Commit and push
7. Open a pull request

## Development Setup

### Requirements
- CMake 3.14+
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Git

### Building
```bash
mkdir build && cd build
cmake ..
make
```

### Running Tests
```bash
make test
# or
ctest --output-on-failure
```

### Running Benchmarks
```bash
./build/quick_metrics_benchmark
```

## Contribution Guidelines

### Code Style
- Follow the Google C++ Style Guide
- Use `clang-format` with the provided `.clang-format` file
- Run `clang-format -i <file>` before committing
- Keep lines under 100 characters
- Use meaningful variable and function names

### Testing
- Write unit tests for all new features
- Ensure all tests pass before submitting PR
- Add benchmarks for performance-critical code
- Aim for high test coverage (>90%)

### Documentation
- Update README.md if adding user-facing features
- Update CLAUDE.MD for architectural changes
- Add inline comments for complex logic
- Document public APIs with clear descriptions

### Commit Messages
- Use clear, descriptive commit messages
- Format: `[type] Brief description`
- Types: feat, fix, docs, test, refactor, perf, chore
- Examples:
  - `[feat] Add HDR histogram support`
  - `[fix] Fix race condition in timer`
  - `[docs] Update installation instructions`

### Pull Requests
- Keep PRs focused on a single feature or fix
- Include tests and documentation
- Reference related issues
- Respond to review comments promptly
- Ensure CI passes

## Areas for Contribution

### High Priority
- HDR Histogram implementation
- Percentile calculations
- Prometheus export format
- Additional export formats
- Performance optimizations

### Medium Priority
- Metric labels/tags
- Additional examples
- Documentation improvements
- Cross-platform testing
- Benchmark comparisons

### Good First Issues
- Documentation typos and improvements
- Additional unit tests
- Code formatting and style fixes
- Example applications

## Performance Considerations

This library prioritizes performance. When contributing:

1. **Benchmark**: Run benchmarks before and after changes
2. **Profile**: Use profiling tools for optimization work
3. **Document**: Explain performance trade-offs in PR
4. **Test**: Verify thread-safety and correctness

Target performance goals:
- Counter/Gauge operations: < 50ns
- Histogram operations: < 100ns
- Timer operations: < 100ns

## Code Review Process

1. Automated checks run on all PRs (CI)
2. Maintainer reviews code and provides feedback
3. Address feedback and update PR
4. Once approved, maintainer merges PR

## Questions?

- Open an issue for questions
- Check CLAUDE.MD for architecture details
- Read existing code and tests for examples

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Thank you for contributing to quick-metrics! 🚀
