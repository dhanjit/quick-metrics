#include <gtest/gtest.h>
#include <quick_metrics/metrics.hpp>
#include <thread>
#include <vector>

using namespace quick_metrics;

TEST(CounterTest, InitialValue) {
    Counter counter;
    EXPECT_EQ(counter.value(), 0);
}

TEST(CounterTest, Increment) {
    Counter counter;
    counter.increment();
    EXPECT_EQ(counter.value(), 1);

    counter.increment(5);
    EXPECT_EQ(counter.value(), 6);
}

TEST(CounterTest, Reset) {
    Counter counter;
    counter.increment(10);
    EXPECT_EQ(counter.value(), 10);

    counter.reset();
    EXPECT_EQ(counter.value(), 0);
}

TEST(CounterTest, ToString) {
    Counter counter;
    counter.increment(42);
    EXPECT_EQ(counter.to_string(), "42");
}

TEST(CounterTest, ThreadSafety) {
    Counter counter;
    const int num_threads = 10;
    const int increments_per_thread = 10000;

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&counter, increments_per_thread]() {
            for (int j = 0; j < increments_per_thread; ++j) {
                counter.increment();
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    EXPECT_EQ(counter.value(), num_threads * increments_per_thread);
}
