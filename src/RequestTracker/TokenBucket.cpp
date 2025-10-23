#include <algorithm>
#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class TokenBucketRateLimiter {
   private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    struct TokenBucket {
        double tokens = 0.0;  // current available tokens
        TimePoint lastRefill = Clock::now();
    };

    struct Bucket {
        std::unordered_map<std::string, TokenBucket> clients;
        std::mutex mtx;
    };

    std::vector<Bucket> buckets;
    std::hash<std::string> hasher;

    const int SHARD_COUNT;
    const double CAPACITY;     // max tokens (burst)
    const double REFILL_RATE;  // tokens per second

    Bucket& getBucket(const std::string& ip) {
        size_t idx = hasher(ip) % SHARD_COUNT;
        return buckets[idx];
    }

   public:
    TokenBucketRateLimiter(int shard_count, double capacity, double refill_rate)
        : SHARD_COUNT(shard_count),
          buckets(shard_count),
          CAPACITY(capacity),
          REFILL_RATE(refill_rate) {}

    bool allowRequest(const std::string& ip) {
        auto now = Clock::now();
        Bucket& bucket = getBucket(ip);
        std::lock_guard<std::mutex> lock(bucket.mtx);

        auto& tb = bucket.clients[ip];
        double elapsed = std::chrono::duration<double>(now - tb.lastRefill).count();

        // Refill tokens since last check
        tb.tokens = std::min(CAPACITY, tb.tokens + elapsed * REFILL_RATE);
        tb.lastRefill = now;

        // Consume one token if available
        if (tb.tokens >= 1.0) {
            tb.tokens -= 1.0;
            return true;  // allowed
        }

        return false;  // not enough tokens
    }
};
