#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class RequestTracker {
   private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    // Each IP keeps a circular buffer of timestamps
    struct RequestWindow {
        std::vector<TimePoint> buffer;
        int head = 0;   // oldest index
        int count = 0;  // valid entries
    };

    struct Bucket {
        std::unordered_map<std::string, RequestWindow> requests;
        std::mutex mtx;
    };

    std::vector<Bucket> buckets;
    std::hash<std::string> hasher;

    const int SHARD_COUNT;
    const int LIMIT;                    // max requests per window
    const std::chrono::seconds WINDOW;  // window duration

    Bucket& getBucket(const std::string& ip) {
        size_t idx = hasher(ip) % SHARD_COUNT;
        return buckets[idx];
    }

   public:
    RequestTracker(int shard_count, int limit_per_window, int window_seconds = 60)
        : SHARD_COUNT(shard_count),
          buckets(shard_count),
          LIMIT(limit_per_window),
          WINDOW(window_seconds) {}

    // Record request; return true if allowed, false if over limit
    bool allowRequest(const std::string& ip) {
        auto now = Clock::now();
        Bucket& bucket = getBucket(ip);
        std::lock_guard<std::mutex> lock(bucket.mtx);

        auto& win = bucket.requests[ip];
        if (win.buffer.empty()) win.buffer.resize(LIMIT);

        // Evict timestamps older than window
        int validCount = 0;
        for (int i = 0; i < win.count; ++i) {
            int idx = (win.head + i) % LIMIT;
            if (win.buffer[idx] > now - WINDOW) win.buffer[validCount++ % LIMIT] = win.buffer[idx];
        }
        win.count = validCount;

        // Check if under limit
        if (win.count >= LIMIT) return false;

        // Insert new timestamp
        int pos = (win.head + win.count) % LIMIT;
        win.buffer[pos] = now;
        win.count++;
        if (win.count == LIMIT) win.head = (win.head + 1) % LIMIT;

        return true;
    }
};
