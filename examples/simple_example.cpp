#include <quick_metrics/metrics.hpp>
#include <iostream>
#include <thread>
#include <chrono>

using namespace quick_metrics;

// Simulate processing requests
void process_request(MetricsCollector& collector, int request_id) {
    // Increment request counter
    auto& requests = collector.counter("http_requests_total");
    requests.increment();

    // Track active connections
    auto& active = collector.gauge("active_connections");
    active.increment();

    // Time the request processing
    auto& latency = collector.timer("request_latency");
    {
        auto timer = latency.scoped();

        // Simulate some work
        std::this_thread::sleep_for(std::chrono::milliseconds(10 + (request_id % 20)));
    }

    // Track request size
    auto& request_size = collector.histogram("request_size_bytes");
    request_size.observe(1024 + (request_id * 100));

    // Decrement active connections
    active.decrement();
}

int main() {
    std::cout << "=== Quick Metrics Example ===\n\n";

    MetricsCollector collector;

    // Process some requests
    std::cout << "Processing 10 requests...\n";
    for (int i = 0; i < 10; ++i) {
        process_request(collector, i);
    }

    std::cout << "\n=== Metrics Summary ===\n\n";

    // List all metrics
    std::cout << "Registered metrics:\n";
    for (const auto& name : collector.list_metrics()) {
        std::cout << "  - " << name << "\n";
    }

    std::cout << "\n=== CSV Export ===\n";
    collector.export_csv(std::cout);

    std::cout << "\n=== JSON Export ===\n";
    collector.export_json(std::cout);

    // Access individual metrics
    auto& requests = collector.counter("http_requests_total");
    auto& latency = collector.timer("request_latency");
    auto& request_size = collector.histogram("request_size_bytes");

    std::cout << "\n=== Detailed Metrics ===\n";
    std::cout << "Total requests: " << requests.value() << "\n";
    std::cout << "Latency stats:\n";
    std::cout << "  Count: " << latency.count() << "\n";
    std::cout << "  Mean: " << latency.mean_ns() / 1e6 << " ms\n";
    std::cout << "  Min: " << latency.min_ns() / 1e6 << " ms\n";
    std::cout << "  Max: " << latency.max_ns() / 1e6 << " ms\n";
    std::cout << "Request size stats:\n";
    std::cout << "  Count: " << request_size.count() << "\n";
    std::cout << "  Mean: " << request_size.mean() << " bytes\n";
    std::cout << "  Min: " << request_size.min() << " bytes\n";
    std::cout << "  Max: " << request_size.max() << " bytes\n";

    return 0;
}
