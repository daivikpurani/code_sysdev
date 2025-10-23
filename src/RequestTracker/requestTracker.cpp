#include <unordered_map>
#include <vector>
#include <deque>
#include <mutex>
#include <string>
#include <functional>
#include <chrono>

class RequestTracker {
private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    struct Bucket {
        std::unordered_map<std::string, std::deque<TimePoint>> requests;
        std::mutex mtx;
    };

    std::vector<Bucket> buckets;
    std::hash<std::string> hasher;
    const int SHARD_COUNT;
    const std::chrono::seconds WINDOW;   // sliding window duration
    const int LIMIT;                     // max requests allowed per window

    Bucket& getBucket(const std::string& ip) {
        size_t index = hasher(ip) % SHARD_COUNT;
        return buckets[index];
    }

public:
    RequestTracker(int shard_count, int limit_per_window, int window_seconds = 60)
        : SHARD_COUNT(shard_count),
          buckets(shard_count),
          WINDOW(window_seconds),
          LIMIT(limit_per_window) {}

    bool allowRequest(const std::string& ip) {
        auto now = Clock::now();
        Bucket& bucket = getBucket(ip);
        std::lock_guard<std::mutex> lock(bucket.mtx);

        auto& dq = bucket.requests[ip];

        // Remove timestamps older than window
        while (!dq.empty() && dq.front() < now - WINDOW)
            dq.pop_front();

        // Check current request count
        if ((int)dq.size() >= LIMIT)
            return false;  // rate limit exceeded

        // Record this request
        dq.push_back(now);
        return true;
    }

    int getRequestCount(const std::string& ip) {
        auto now = Clock::now();
        Bucket& bucket = getBucket(ip);
        std::lock_guard<std::mutex> lock(bucket.mtx);

        auto& dq = bucket.requests[ip];
        while (!dq.empty() && dq.front() < now - WINDOW)
            dq.pop_front();

        return dq.size();
    }
};
