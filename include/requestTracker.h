#ifndef REQUEST_TRACKER_H
#define REQUEST_TRACKER_H

#include <chrono>
#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>

using namespace std;

class requestTracker {
   private:
    std::unordered_map<std::string, std::deque<long long>> mp;
    int window = 4 * 1000;  // 4 seconds in milliseconds
    unordered_map<string, mutex> keyLocks;
    mutex globalLock;

    void Cleanup(std::string ip, long long currentTime);
    long long now();

   public:
    void RecordRequest(std::string ip);
    int getCount(std::string ip);
};

#endif  // REQUEST_TRACKER_H
