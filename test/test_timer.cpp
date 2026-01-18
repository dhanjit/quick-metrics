#include <gtest/gtest.h>
#include <quick_metrics/metrics.hpp>
#include <chrono>
#include <thread>

using namespace quick_metrics;

TEST(TimerTest, InitialValues) {
    Timer timer;
    EXPECT_EQ(timer.count(), 0);
    EXPECT_EQ(timer.sum_ns(), 0);
}

TEST(TimerTest, ObserveDuration) {
    Timer timer;
    auto duration = std::chrono::nanoseconds(1000);
    timer.observe(duration);

    EXPECT_EQ(timer.count(), 1);
    EXPECT_EQ(timer.sum_ns(), 1000);
    EXPECT_EQ(timer.min_ns(), 1000);
    EXPECT_EQ(timer.max_ns(), 1000);
}

TEST(TimerTest, ScopedTimer) {
    Timer timer;

    {
        auto scoped = timer.scoped();
        std::this_thread::sleep_for(std::chrono::microseconds(100));
    }

    EXPECT_EQ(timer.count(), 1);
    EXPECT_GT(timer.sum_ns(), 0);
    EXPECT_GT(timer.min_ns(), 0);
    EXPECT_GT(timer.max_ns(), 0);
}

TEST(TimerTest, MultipleScopedTimers) {
    Timer timer;

    for (int i = 0; i < 5; ++i) {
        auto scoped = timer.scoped();
        std::this_thread::sleep_for(std::chrono::microseconds(10));
    }

    EXPECT_EQ(timer.count(), 5);
    EXPECT_GT(timer.mean_ns(), 0);
}

TEST(TimerTest, Reset) {
    Timer timer;
    timer.observe(std::chrono::nanoseconds(1000));

    timer.reset();

    EXPECT_EQ(timer.count(), 0);
    EXPECT_EQ(timer.sum_ns(), 0);
}

TEST(TimerTest, ToString) {
    Timer timer;
    timer.observe(std::chrono::nanoseconds(1000));

    std::string str = timer.to_string();
    EXPECT_NE(str.find("count=1"), std::string::npos);
    EXPECT_NE(str.find("sum=1000"), std::string::npos);
}
