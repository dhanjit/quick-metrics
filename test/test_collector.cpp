#include <gtest/gtest.h>
#include <quick_metrics/metrics.hpp>
#include <sstream>

using namespace quick_metrics;

TEST(MetricsCollectorTest, CreateCounter) {
    MetricsCollector collector;
    auto& counter = collector.counter("test_counter");
    counter.increment();

    EXPECT_EQ(counter.value(), 1);
}

TEST(MetricsCollectorTest, CreateGauge) {
    MetricsCollector collector;
    auto& gauge = collector.gauge("test_gauge");
    gauge.set(42);

    EXPECT_EQ(gauge.value(), 42);
}

TEST(MetricsCollectorTest, CreateHistogram) {
    MetricsCollector collector;
    auto& histogram = collector.histogram("test_histogram");
    histogram.observe(100);

    EXPECT_EQ(histogram.count(), 1);
    EXPECT_EQ(histogram.sum(), 100);
}

TEST(MetricsCollectorTest, CreateTimer) {
    MetricsCollector collector;
    auto& timer = collector.timer("test_timer");
    timer.observe(std::chrono::nanoseconds(1000));

    EXPECT_EQ(timer.count(), 1);
}

TEST(MetricsCollectorTest, GetSameMetric) {
    MetricsCollector collector;
    auto& counter1 = collector.counter("test_counter");
    auto& counter2 = collector.counter("test_counter");

    counter1.increment();
    EXPECT_EQ(counter2.value(), 1);
}

TEST(MetricsCollectorTest, ResetAll) {
    MetricsCollector collector;
    auto& counter = collector.counter("test_counter");
    auto& gauge = collector.gauge("test_gauge");

    counter.increment(10);
    gauge.set(42);

    collector.reset_all();

    EXPECT_EQ(counter.value(), 0);
    EXPECT_EQ(gauge.value(), 0);
}

TEST(MetricsCollectorTest, ListMetrics) {
    MetricsCollector collector;
    collector.counter("counter1");
    collector.gauge("gauge1");
    collector.histogram("histogram1");

    auto metrics = collector.list_metrics();
    EXPECT_EQ(metrics.size(), 3);

    // Should be sorted
    EXPECT_EQ(metrics[0], "counter1");
    EXPECT_EQ(metrics[1], "gauge1");
    EXPECT_EQ(metrics[2], "histogram1");
}

TEST(MetricsCollectorTest, ExportCSV) {
    MetricsCollector collector;
    auto& counter = collector.counter("requests_total");
    counter.increment(100);

    std::ostringstream oss;
    collector.export_csv(oss);

    std::string output = oss.str();
    EXPECT_NE(output.find("metric_name,value"), std::string::npos);
    EXPECT_NE(output.find("requests_total,100"), std::string::npos);
}

TEST(MetricsCollectorTest, ExportJSON) {
    MetricsCollector collector;
    auto& counter = collector.counter("requests_total");
    counter.increment(100);

    std::ostringstream oss;
    collector.export_json(oss);

    std::string output = oss.str();
    EXPECT_NE(output.find("requests_total"), std::string::npos);
    EXPECT_NE(output.find("100"), std::string::npos);
}
