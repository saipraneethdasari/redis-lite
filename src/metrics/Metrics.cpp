#include "Metrics.h"


Metrics::Metrics()
    : startTime_(std::chrono::steady_clock::now())
{
}

void Metrics::recordSet()
{
    setOperations_.fetch_add(
        1,
        std::memory_order_relaxed);

    totalOperations_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::recordGet()
{
    getOperations_.fetch_add(
        1,
        std::memory_order_relaxed);

    totalOperations_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::recordDel()
{
    delOperations_.fetch_add(
        1,
        std::memory_order_relaxed);

    totalOperations_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::recordGetHit()
{
    getHits_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::recordGetMiss()
{
    getMisses_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::recordLatency(
    std::chrono::nanoseconds latency)
{
    totalLatencyNanoseconds_.fetch_add(
        static_cast<std::uint64_t>(
            latency.count()),
        std::memory_order_relaxed);
}

void Metrics::connectionOpened()
{
    activeConnections_.fetch_add(
        1,
        std::memory_order_relaxed);
}

void Metrics::connectionClosed()
{
    activeConnections_.fetch_sub(
        1,
        std::memory_order_relaxed);
}

std::uint64_t Metrics::totalOperations() const
{
    return totalOperations_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::setOperations() const
{
    return setOperations_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::getOperations() const
{
    return getOperations_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::delOperations() const
{
    return delOperations_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::getHits() const
{
    return getHits_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::getMisses() const
{
    return getMisses_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::totalLatencyNanoseconds() const
{
    return totalLatencyNanoseconds_.load(
        std::memory_order_relaxed);
}

std::uint64_t Metrics::activeConnections() const
{
    return activeConnections_.load(
        std::memory_order_relaxed);
}

double Metrics::averageLatencyMicroseconds() const
{
    const auto operations =
        totalOperations();

    if (operations == 0)
    {
        return 0.0;
    }

    const auto totalNanoseconds =
        totalLatencyNanoseconds();

    return static_cast<double>(
        totalNanoseconds) /
        static_cast<double>(operations) /
        1000.0;
}

double Metrics::hitRate() const
{
    const auto hits = getHits();

    const auto misses = getMisses();

    const auto totalGets =
        hits + misses;

    if (totalGets == 0)
    {
        return 0.0;
    }

    return static_cast<double>(hits) /
           static_cast<double>(totalGets);
}

double Metrics::operationsPerSecond() const
{
    const auto elapsed =
        std::chrono::duration<double>(
            std::chrono::steady_clock::now() -
            startTime_)
            .count();

    if (elapsed <= 0.0)
    {
        return 0.0;
    }

    return static_cast<double>(
        totalOperations()) /
        elapsed;
}

void Metrics::reset()
{
    setOperations_.store(
        0,
        std::memory_order_relaxed);

    getOperations_.store(
        0,
        std::memory_order_relaxed);

    delOperations_.store(
        0,
        std::memory_order_relaxed);

    getHits_.store(
        0,
        std::memory_order_relaxed);

    getMisses_.store(
        0,
        std::memory_order_relaxed);

    totalLatencyNanoseconds_.store(
        0,
        std::memory_order_relaxed);

    totalOperations_.store(
        0,
        std::memory_order_relaxed);

    activeConnections_.store(
        0,
        std::memory_order_relaxed);

    startTime_ =
        std::chrono::steady_clock::now();
}

std::string Metrics::stats() const
{
    std::ostringstream output;

    output << std::fixed
           << std::setprecision(2);

    output << "total_operations="
           << totalOperations()
           << "\n";

    output << "set="
           << setOperations()
           << "\n";

    output << "get="
           << getOperations()
           << "\n";

    output << "del="
           << delOperations()
           << "\n";

    output << "get_hits="
           << getHits()
           << "\n";

    output << "get_misses="
           << getMisses()
           << "\n";

    output << "hit_rate="
           << (hitRate() * 100.0)
           << "%\n";

    output << "avg_latency_us="
           << averageLatencyMicroseconds()
           << "\n";

    output << "ops_per_sec="
           << operationsPerSecond()
           << "\n";

    output << "active_connections="
           << activeConnections()
           << "\n";

    return output.str();
}