#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class RequestTracker {
   private:
    struct Bucket {
        std::unordered_map<std::string, int> counts;
        std::mutex mtx;
    };

    std::vector<Bucket> buckets;
    std::hash<std::string> hasher;
    const int SHARD_COUNT;

    // Pick bucket based on hashed IP
    Bucket& getBucket(const std::string& ip) {
        size_t index = hasher(ip) % SHARD_COUNT;
        return buckets[index];
    }

   public:
    explicit RequestTracker(int shard_count) : SHARD_COUNT(shard_count), buckets(shard_count) {}

    // Thread-safe increment
    void incrementCount(const std::string& ip) {
        Bucket& b = getBucket(ip);
        std::lock_guard<std::mutex> lock(b.mtx);
        b.counts[ip]++;
    }

    // Thread-safe read
    int getCount(const std::string& ip) {
        Bucket& b = getBucket(ip);
        std::lock_guard<std::mutex> lock(b.mtx);
        auto it = b.counts.find(ip);
        return it == b.counts.end() ? 0 : it->second;
    }

    // Reset IP counter
    void resetCount(const std::string& ip) {
        Bucket& b = getBucket(ip);
        std::lock_guard<std::mutex> lock(b.mtx);
        b.counts[ip] = 0;
    }
};
