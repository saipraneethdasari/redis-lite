#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstddef>
#include <string>
#include <iomanip>
#include <sstream>

class Metrics
{
public:

    Metrics();

    Metrics(const Metrics&) = delete;
    Metrics& operator=(const Metrics&) = delete;

    // Operation counters
    void recordSet();

    void recordGet();

    void recordDel();

    // GET result counters
    void recordGetHit();

    void recordGetMiss();

    // Latency
    void recordLatency(
        std::chrono::nanoseconds latency);

    // Connections
    void connectionOpened();

    void connectionClosed();

    // Queries
    std::uint64_t totalOperations() const;

    std::uint64_t setOperations() const;

    std::uint64_t getOperations() const;

    std::uint64_t delOperations() const;

    std::uint64_t getHits() const;

    std::uint64_t getMisses() const;

    std::uint64_t totalLatencyNanoseconds() const;

    std::uint64_t activeConnections() const;

    double averageLatencyMicroseconds() const;

    double hitRate() const;

    double operationsPerSecond() const;

    std::string stats() const;

    void reset();

private:

    std::atomic<std::uint64_t> setOperations_{0};

    std::atomic<std::uint64_t> getOperations_{0};

    std::atomic<std::uint64_t> delOperations_{0};

    std::atomic<std::uint64_t> getHits_{0};

    std::atomic<std::uint64_t> getMisses_{0};

    std::atomic<std::uint64_t> totalLatencyNanoseconds_{0};

    std::atomic<std::uint64_t> activeConnections_{0};

    std::atomic<std::uint64_t> totalOperations_{0};

    std::chrono::steady_clock::time_point startTime_;
};