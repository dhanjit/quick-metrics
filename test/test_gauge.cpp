#include <gtest/gtest.h>
#include <quick_metrics/metrics.hpp>
#include <thread>
#include <vector>

using namespace quick_metrics;

TEST(GaugeTest, InitialValue) {
    Gauge gauge;
    EXPECT_EQ(gauge.value(), 0);
}

TEST(GaugeTest, Set) {
    Gauge gauge;
    gauge.set(42);
    EXPECT_EQ(gauge.value(), 42);

    gauge.set(-10);
    EXPECT_EQ(gauge.value(), -10);
}

TEST(GaugeTest, Increment) {
    Gauge gauge;
    gauge.increment();
    EXPECT_EQ(gauge.value(), 1);

    gauge.increment(5);
    EXPECT_EQ(gauge.value(), 6);
}

TEST(GaugeTest, Decrement) {
    Gauge gauge;
    gauge.set(10);
    gauge.decrement();
    EXPECT_EQ(gauge.value(), 9);

    gauge.decrement(5);
    EXPECT_EQ(gauge.value(), 4);
}

TEST(GaugeTest, Reset) {
    Gauge gauge;
    gauge.set(100);
    EXPECT_EQ(gauge.value(), 100);

    gauge.reset();
    EXPECT_EQ(gauge.value(), 0);
}

TEST(GaugeTest, ToString) {
    Gauge gauge;
    gauge.set(-42);
    EXPECT_EQ(gauge.to_string(), "-42");
}

TEST(GaugeTest, ThreadSafety) {
    Gauge gauge;
    const int num_threads = 10;
    const int operations_per_thread = 10000;

    std::vector<std::thread> threads;

    // Half increment, half decrement
    for (int i = 0; i < num_threads / 2; ++i) {
        threads.emplace_back([&gauge, operations_per_thread]() {
            for (int j = 0; j < operations_per_thread; ++j) {
                gauge.increment();
            }
        });
    }

    for (int i = 0; i < num_threads / 2; ++i) {
        threads.emplace_back([&gauge, operations_per_thread]() {
            for (int j = 0; j < operations_per_thread; ++j) {
                gauge.decrement();
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    // Should balance to 0
    EXPECT_EQ(gauge.value(), 0);
}
