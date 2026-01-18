# Benchmark System Documentation

## Overview

The quick-metrics project includes an automated benchmark system that continuously monitors performance and displays results dynamically in the README and on GitHub Pages.

## How It Works

### 1. Automated Benchmarking

Every push to the `main` branch triggers the benchmark workflow:

1. **Build**: Compiles the benchmarks in Release mode
2. **Run**: Executes Google Benchmark suite
3. **Parse**: Extracts results from JSON output
4. **Update**: Automatically updates README.md with latest metrics
5. **Store**: Archives results on gh-pages branch for history
6. **Publish**: Generates HTML visualization

### 2. Pull Request Integration

When you open a PR, the benchmark workflow:
- Runs benchmarks on the PR code
- Posts results as a PR comment
- Compares against main branch (if history exists)
- Uploads results as artifacts

### 3. GitHub Actions Workflows

#### CI Workflow (`.github/workflows/ci.yml`)
- Runs on every push and PR
- Tests on multiple platforms (Ubuntu, macOS)
- Tests with multiple compilers (GCC, Clang)
- Runs all unit tests

#### Benchmark Workflow (`.github/workflows/benchmarks.yml`)
- Runs benchmarks on main branch pushes
- Automatically updates README.md
- Posts results to PR comments
- Stores historical data on gh-pages

## Performance Targets

| Metric | Target | Description |
|--------|--------|-------------|
| Counter increment | < 50ns | Single atomic add operation |
| Gauge set/update | < 50ns | Single atomic store/add |
| Histogram observe | < 100ns | Multiple atomic ops for aggregation |
| Timer record | < 100ns | Histogram + duration measurement |

## Badges

The README displays real-time status badges:

- **CI Badge**: Shows build/test status
- **Benchmark Badge**: Shows benchmark workflow status
- **License Badge**: Displays project license

## Running Benchmarks Locally

### Prerequisites
```bash
cmake 3.14+
C++17 compiler
Google Benchmark (auto-fetched by CMake)
```

### Build and Run
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make quick_metrics_benchmark
./quick_metrics_benchmark
```

### Options
```bash
# Run with specific filter
./quick_metrics_benchmark --benchmark_filter=Counter

# Output as JSON
./quick_metrics_benchmark --benchmark_format=json --benchmark_out=results.json

# Run with different repetitions
./quick_metrics_benchmark --benchmark_repetitions=10

# Show time in microseconds
./quick_metrics_benchmark --benchmark_time_unit=us
```

## Scripts

### `update_readme_benchmarks.py`

Parses benchmark JSON and updates README.md with results table.

**Usage:**
```bash
python3 scripts/update_readme_benchmarks.py build/benchmark_results.json
```

**Features:**
- Parses Google Benchmark JSON format
- Creates markdown table with results
- Adds status indicators (✅/⚠️) based on targets
- Updates README.md automatically
- Preserves existing content

### `generate_benchmark_page.py`

Generates an HTML visualization page for GitHub Pages.

**Usage:**
```bash
python3 scripts/generate_benchmark_page.py build/benchmark_results.json
```

**Features:**
- Creates interactive HTML dashboard
- Uses Chart.js for visualizations
- Shows metric cards with status
- Displays performance comparison chart
- Mobile-responsive design

## Benchmark Storage

Historical benchmarks are stored on the `gh-pages` branch:

```
gh-pages/
└── benchmarks/
    ├── benchmark_20260118_120000.json
    ├── benchmark_20260118_150000.json
    └── ...
```

- Keeps last 30 benchmark runs
- Timestamped filenames
- JSON format for easy parsing
- Can be used for trend analysis

## Viewing Results

### In README
The main README.md is automatically updated with latest results after each benchmark run.

### On GitHub Actions
Navigate to: `Actions > Benchmarks > Latest Run`

### As Artifacts
Download benchmark results from workflow artifacts:
1. Go to Actions tab
2. Click on a workflow run
3. Download "benchmark-results" artifact

### GitHub Pages (Future)
Once gh-pages is set up:
`https://dhanjit.github.io/quick-metrics/benchmarks/`

## Interpreting Results

### Status Indicators

- ✅ **Green check**: Performance meets or exceeds target
- ⚠️ **Warning**: Performance exceeds target threshold

### Time Units

- **ns** (nanoseconds): < 1,000 ns
- **μs** (microseconds): 1,000 - 999,999 ns
- **ms** (milliseconds): ≥ 1,000,000 ns

### What to Watch

1. **Regressions**: Time increasing over commits
2. **Variability**: Inconsistent results across runs
3. **Platform differences**: Different performance on OS/compiler
4. **Threshold violations**: Any benchmark exceeding target

## Troubleshooting

### Benchmarks Failing

**Issue**: Benchmark workflow fails
**Solutions**:
- Check if code compiles in Release mode
- Verify Google Benchmark dependency
- Check for infinite loops or crashes

### README Not Updating

**Issue**: README.md not updating with results
**Solutions**:
- Ensure workflow has `contents: write` permission
- Check if script runs successfully in workflow logs
- Verify JSON output format is correct

### Performance Regression

**Issue**: Benchmarks suddenly slower
**Solutions**:
- Review recent code changes
- Check for added allocations or locks
- Profile with tools like `perf` or `valgrind`
- Compare generated assembly code

## Best Practices

### Writing Benchmarks

1. **Isolate**: Benchmark one thing at a time
2. **Warmup**: Let CPU caches warm up
3. **Repetitions**: Run multiple times for accuracy
4. **State**: Use benchmark state for complex setups
5. **Reality**: Benchmark realistic use cases

### Maintaining Performance

1. **Monitor**: Check benchmark results after each change
2. **Profile**: Use profilers to find bottlenecks
3. **Test**: Verify optimizations actually help
4. **Document**: Explain performance trade-offs

### CI/CD Integration

1. **Fast feedback**: Keep benchmarks quick (< 1 min)
2. **Fail fast**: Fail PR if performance regresses significantly
3. **Artifact**: Always save results for analysis
4. **Notify**: Alert team of performance changes

## Future Enhancements

- [ ] Benchmark comparison between branches
- [ ] Automatic regression detection
- [ ] Performance trend graphs
- [ ] Historical comparison dashboard
- [ ] Slack/email notifications for regressions
- [ ] Per-commit performance tracking
- [ ] Benchmark on multiple CPU architectures

## Related Documentation

- [Google Benchmark Documentation](https://github.com/google/benchmark)
- [GitHub Actions Documentation](https://docs.github.com/en/actions)
- [CONTRIBUTING.md](../CONTRIBUTING.md) - How to contribute
- [CLAUDE.MD](../CLAUDE.MD) - Architecture details

---

**Last Updated**: 2026-01-18
