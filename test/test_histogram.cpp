#include <gtest/gtest.h>
#include <quick_metrics/metrics.hpp>
#include <thread>
#include <vector>

using namespace quick_metrics;

TEST(HistogramTest, InitialValues) {
    Histogram histogram;
    EXPECT_EQ(histogram.count(), 0);
    EXPECT_EQ(histogram.sum(), 0);
    EXPECT_EQ(histogram.mean(), 0.0);
}

TEST(HistogramTest, SingleObservation) {
    Histogram histogram;
    histogram.observe(100);

    EXPECT_EQ(histogram.count(), 1);
    EXPECT_EQ(histogram.sum(), 100);
    EXPECT_EQ(histogram.min(), 100);
    EXPECT_EQ(histogram.max(), 100);
    EXPECT_DOUBLE_EQ(histogram.mean(), 100.0);
}

TEST(HistogramTest, MultipleObservations) {
    Histogram histogram;
    histogram.observe(10);
    histogram.observe(20);
    histogram.observe(30);

    EXPECT_EQ(histogram.count(), 3);
    EXPECT_EQ(histogram.sum(), 60);
    EXPECT_EQ(histogram.min(), 10);
    EXPECT_EQ(histogram.max(), 30);
    EXPECT_DOUBLE_EQ(histogram.mean(), 20.0);
}

TEST(HistogramTest, NegativeValues) {
    Histogram histogram;
    histogram.observe(-10);
    histogram.observe(0);
    histogram.observe(10);

    EXPECT_EQ(histogram.count(), 3);
    EXPECT_EQ(histogram.sum(), 0);
    EXPECT_EQ(histogram.min(), -10);
    EXPECT_EQ(histogram.max(), 10);
    EXPECT_DOUBLE_EQ(histogram.mean(), 0.0);
}

TEST(HistogramTest, Reset) {
    Histogram histogram;
    histogram.observe(100);
    histogram.observe(200);

    histogram.reset();

    EXPECT_EQ(histogram.count(), 0);
    EXPECT_EQ(histogram.sum(), 0);
}

TEST(HistogramTest, ToString) {
    Histogram histogram;
    histogram.observe(10);
    histogram.observe(20);
    histogram.observe(30);

    std::string str = histogram.to_string();
    EXPECT_NE(str.find("count=3"), std::string::npos);
    EXPECT_NE(str.find("sum=60"), std::string::npos);
    EXPECT_NE(str.find("min=10"), std::string::npos);
    EXPECT_NE(str.find("max=30"), std::string::npos);
}

TEST(HistogramTest, ThreadSafety) {
    Histogram histogram;
    const int num_threads = 10;
    const int observations_per_thread = 10000;

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&histogram, i, observations_per_thread]() {
            for (int j = 0; j < observations_per_thread; ++j) {
                histogram.observe(i * 10 + j);
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    EXPECT_EQ(histogram.count(), num_threads * observations_per_thread);
}
