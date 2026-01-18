#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <shared_mutex>

namespace quick_metrics {

// Base metric interface
class Metric {
public:
    virtual ~Metric() = default;
    virtual void reset() = 0;
    virtual std::string to_string() const = 0;
};

// Counter: monotonically increasing metric
class Counter : public Metric {
public:
    Counter() : value_(0) {}

    void increment(uint64_t delta = 1) {
        value_.fetch_add(delta, std::memory_order_relaxed);
    }

    uint64_t value() const {
        return value_.load(std::memory_order_relaxed);
    }

    void reset() override {
        value_.store(0, std::memory_order_relaxed);
    }

    std::string to_string() const override {
        return std::to_string(value());
    }

private:
    std::atomic<uint64_t> value_;
};

// Gauge: value that can increase or decrease
class Gauge : public Metric {
public:
    Gauge() : value_(0) {}

    void set(int64_t val) {
        value_.store(val, std::memory_order_relaxed);
    }

    void increment(int64_t delta = 1) {
        value_.fetch_add(delta, std::memory_order_relaxed);
    }

    void decrement(int64_t delta = 1) {
        value_.fetch_sub(delta, std::memory_order_relaxed);
    }

    int64_t value() const {
        return value_.load(std::memory_order_relaxed);
    }

    void reset() override {
        value_.store(0, std::memory_order_relaxed);
    }

    std::string to_string() const override {
        return std::to_string(value());
    }

private:
    std::atomic<int64_t> value_;
};

// Histogram: track distribution of values
class Histogram : public Metric {
public:
    Histogram() : count_(0), sum_(0), min_(INT64_MAX), max_(INT64_MIN) {}

    void observe(int64_t value) {
        count_.fetch_add(1, std::memory_order_relaxed);
        sum_.fetch_add(value, std::memory_order_relaxed);

        // Update min
        int64_t old_min = min_.load(std::memory_order_relaxed);
        while (value < old_min &&
               !min_.compare_exchange_weak(old_min, value, std::memory_order_relaxed)) {}

        // Update max
        int64_t old_max = max_.load(std::memory_order_relaxed);
        while (value > old_max &&
               !max_.compare_exchange_weak(old_max, value, std::memory_order_relaxed)) {}
    }

    uint64_t count() const {
        return count_.load(std::memory_order_relaxed);
    }

    int64_t sum() const {
        return sum_.load(std::memory_order_relaxed);
    }

    int64_t min() const {
        return min_.load(std::memory_order_relaxed);
    }

    int64_t max() const {
        return max_.load(std::memory_order_relaxed);
    }

    double mean() const {
        uint64_t c = count();
        return c > 0 ? static_cast<double>(sum()) / c : 0.0;
    }

    void reset() override {
        count_.store(0, std::memory_order_relaxed);
        sum_.store(0, std::memory_order_relaxed);
        min_.store(INT64_MAX, std::memory_order_relaxed);
        max_.store(INT64_MIN, std::memory_order_relaxed);
    }

    std::string to_string() const override {
        return "count=" + std::to_string(count()) +
               ",sum=" + std::to_string(sum()) +
               ",mean=" + std::to_string(mean()) +
               ",min=" + std::to_string(min()) +
               ",max=" + std::to_string(max());
    }

private:
    std::atomic<uint64_t> count_;
    std::atomic<int64_t> sum_;
    std::atomic<int64_t> min_;
    std::atomic<int64_t> max_;
};

// Timer: specialized histogram for duration measurements
class Timer : public Metric {
public:
    using clock_type = std::chrono::high_resolution_clock;
    using time_point = std::chrono::time_point<clock_type>;
    using duration = std::chrono::nanoseconds;

    Timer() : histogram_() {}

    // RAII-style timing helper
    class ScopedTimer {
    public:
        explicit ScopedTimer(Timer& timer)
            : timer_(timer), start_(clock_type::now()) {}

        ~ScopedTimer() {
            auto end = clock_type::now();
            auto elapsed = std::chrono::duration_cast<duration>(end - start_);
            timer_.observe(elapsed);
        }

        ScopedTimer(const ScopedTimer&) = delete;
        ScopedTimer& operator=(const ScopedTimer&) = delete;

    private:
        Timer& timer_;
        time_point start_;
    };

    void observe(duration d) {
        histogram_.observe(d.count());
    }

    ScopedTimer scoped() {
        return ScopedTimer(*this);
    }

    uint64_t count() const { return histogram_.count(); }
    int64_t sum_ns() const { return histogram_.sum(); }
    int64_t min_ns() const { return histogram_.min(); }
    int64_t max_ns() const { return histogram_.max(); }
    double mean_ns() const { return histogram_.mean(); }

    void reset() override {
        histogram_.reset();
    }

    std::string to_string() const override {
        return histogram_.to_string();
    }

private:
    Histogram histogram_;
};

// MetricsCollector: manages all metrics
class MetricsCollector {
public:
    MetricsCollector() = default;

    Counter& counter(const std::string& name) {
        return get_or_create<Counter>(name);
    }

    Gauge& gauge(const std::string& name) {
        return get_or_create<Gauge>(name);
    }

    Histogram& histogram(const std::string& name) {
        return get_or_create<Histogram>(name);
    }

    Timer& timer(const std::string& name) {
        return get_or_create<Timer>(name);
    }

    void reset_all() {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        for (auto& [name, metric] : metrics_) {
            metric->reset();
        }
    }

    void export_csv(std::ostream& os) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);

        // Header
        os << "metric_name,value\n";

        // Data
        for (const auto& [name, metric] : metrics_) {
            os << name << "," << metric->to_string() << "\n";
        }
    }

    void export_json(std::ostream& os) const {
        std::shared_lock<std::shared_mutex> lock(mutex_);

        os << "{\n";
        bool first = true;
        for (const auto& [name, metric] : metrics_) {
            if (!first) os << ",\n";
            os << "  \"" << name << "\": \"" << metric->to_string() << "\"";
            first = false;
        }
        os << "\n}\n";
    }

    std::vector<std::string> list_metrics() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        std::vector<std::string> names;
        names.reserve(metrics_.size());
        for (const auto& [name, _] : metrics_) {
            names.push_back(name);
        }
        std::sort(names.begin(), names.end());
        return names;
    }

private:
    template<typename T>
    T& get_or_create(const std::string& name) {
        {
            std::shared_lock<std::shared_mutex> lock(mutex_);
            auto it = metrics_.find(name);
            if (it != metrics_.end()) {
                return *static_cast<T*>(it->second.get());
            }
        }

        std::unique_lock<std::shared_mutex> lock(mutex_);
        auto [it, inserted] = metrics_.emplace(name, std::make_unique<T>());
        return *static_cast<T*>(it->second.get());
    }

    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, std::unique_ptr<Metric>> metrics_;
};

} // namespace quick_metrics
