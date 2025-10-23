#include <algorithm>
#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class LeakyBucketRateLimiter {
   private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    struct State {
        double water = 0.0;  // current fill level
        TimePoint lastLeak = Clock::now();
    };

    struct Bucket {
        std::unordered_map<std::string, State> clients;
        std::mutex mtx;
    };

    std::vector<Bucket> buckets;
    std::hash<std::string> hasher;

    const int SHARD_COUNT;
    const double CAPACITY;   // bucket size
    const double LEAK_RATE;  // leak rate (requests/sec)

    Bucket& getBucket(const std::string& ip) {
        size_t idx = hasher(ip) % SHARD_COUNT;
        return buckets[idx];
    }

   public:
    LeakyBucketRateLimiter(int shard_count, double capacity, double leak_rate)
        : SHARD_COUNT(shard_count),
          buckets(shard_count),
          CAPACITY(capacity),
          LEAK_RATE(leak_rate) {}

    bool allowRequest(const std::string& ip) {
        auto now = Clock::now();
        Bucket& bucket = getBucket(ip);
        std::lock_guard<std::mutex> lock(bucket.mtx);

        auto& s = bucket.clients[ip];
        double elapsed = std::chrono::duration<double>(now - s.lastLeak).count();

        // Drain water since last time
        s.water = std::max(0.0, s.water - elapsed * LEAK_RATE);
        s.lastLeak = now;

        // Try adding this request
        if (s.water + 1.0 <= CAPACITY) {
            s.water += 1.0;
            return true;  // allowed
        }
        return false;  // overflow → reject
    }
};
