#include <benchmark/benchmark.h>
#include <quick_metrics/metrics.hpp>

using namespace quick_metrics;

static void BM_CounterIncrement(benchmark::State& state) {
    Counter counter;
    for (auto _ : state) {
        counter.increment();
        benchmark::DoNotOptimize(counter.value());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_CounterIncrement);

static void BM_GaugeSet(benchmark::State& state) {
    Gauge gauge;
    int64_t value = 0;
    for (auto _ : state) {
        gauge.set(value++);
        benchmark::DoNotOptimize(gauge.value());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_GaugeSet);

static void BM_GaugeIncrement(benchmark::State& state) {
    Gauge gauge;
    for (auto _ : state) {
        gauge.increment();
        benchmark::DoNotOptimize(gauge.value());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_GaugeIncrement);

static void BM_HistogramObserve(benchmark::State& state) {
    Histogram histogram;
    int64_t value = 0;
    for (auto _ : state) {
        histogram.observe(value++);
        benchmark::DoNotOptimize(histogram.count());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_HistogramObserve);

static void BM_TimerObserve(benchmark::State& state) {
    Timer timer;
    auto duration = std::chrono::nanoseconds(1000);
    for (auto _ : state) {
        timer.observe(duration);
        benchmark::DoNotOptimize(timer.count());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_TimerObserve);

static void BM_TimerScoped(benchmark::State& state) {
    Timer timer;
    for (auto _ : state) {
        auto scoped = timer.scoped();
        benchmark::DoNotOptimize(timer.count());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_TimerScoped);

static void BM_CollectorCounterAccess(benchmark::State& state) {
    MetricsCollector collector;
    for (auto _ : state) {
        auto& counter = collector.counter("test_counter");
        counter.increment();
        benchmark::DoNotOptimize(counter.value());
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_CollectorCounterAccess);

static void BM_CollectorMultipleMetrics(benchmark::State& state) {
    MetricsCollector collector;
    int i = 0;
    for (auto _ : state) {
        auto& counter = collector.counter("counter_" + std::to_string(i % 10));
        counter.increment();
        i++;
    }
    state.SetItemsProcessed(state.iterations());
}
BENCHMARK(BM_CollectorMultipleMetrics);

BENCHMARK_MAIN();
