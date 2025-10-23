#include <unordered_map>
#include <string>

class RequestCounter {
private:
    std::unordered_map<std::string, int> counts;

public:
    // Increment request count for given IP
    void incrementCount(const std::string& ip) {
        counts[ip]++;
    }

    // Get current count for given IP
    int getCount(const std::string& ip) {
        return counts[ip];
    }

    // Reset counter for an IP
    void resetCount(const std::string& ip) {
        counts[ip] = 0;
    }
};
