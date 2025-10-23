// ============================================================
// File: VersionedKV_OptimizedAtomic.cpp
// Author: Daivik Purani
// Description:
//   Lock-free reads & CAS-updated writes using atomic shared_ptr to immutable map.
//   - current_ is a shared_ptr<const Map>. Reads use std::atomic_load (lock-free).
//   - put() uses a CAS loop: load -> clone -> try CAS; retry on contention.
//   - snapshot() captures the pointer (O(1)) and stores for versioned reads.
//   - Extremely efficient for many readers, moderate writers.
// 
// NOTE on types:
//   Uses std::string key/value. To change, replace std::string accordingly.
// 
// Build/Run (C++17):
//   g++ -std=c++17 -pthread VersionedKV_OptimizedAtomic.cpp -o kv_atomic && ./kv_atomic
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <atomic>
#include <mutex>

class VersionedKV {
private:
    using Map = std::unordered_map<std::string, std::string>;
    std::shared_ptr<const Map> current_;
    std::vector<std::shared_ptr<const Map>> versions_; // snapshots
    mutable std::mutex snap_mtx_; // protects versions_

public:
    VersionedKV() : current_(std::make_shared<Map>()) {}

    void put(const std::string& key, const std::string& value) {
        while (true) {
            auto cur = std::atomic_load(&current_);
            auto next = std::make_shared<Map>(*cur);
            (*next)[key] = value;
            if (std::atomic_compare_exchange_weak(&current_, &cur, std::shared_ptr<const Map>(next))) {
                break; // success
            }
        }
    }

    std::optional<std::string> get(const std::string& key) const {
        auto cur = std::atomic_load(&current_);
        auto it = cur->find(key);
        if (it == cur->end()) return std::nullopt;
        return it->second;
    }

    int snapshot() {
        auto cur = std::atomic_load(&current_);
        std::lock_guard<std::mutex> lock(snap_mtx_);
        versions_.push_back(cur);
        return static_cast<int>(versions_.size() - 1);
    }

    std::optional<std::string> get_from_snapshot(const std::string& key, int version_id) const {
        std::lock_guard<std::mutex> lock(snap_mtx_);
        if (version_id < 0 || version_id >= static_cast<int>(versions_.size())) return std::nullopt;
        auto snap = versions_[static_cast<size_t>(version_id)];
        auto it = snap->find(key);
        if (it == snap->end()) return std::nullopt;
        return it->second;
    }
};

int main() {
    VersionedKV kv;
    kv.put("key", "v1");
    int v0 = kv.snapshot();
    kv.put("key", "v2");
    int v1 = kv.snapshot();
    kv.put("other", "x");

    std::cout << "Latest key=" << *kv.get("key") << "\n";
    std::cout << "v0 key=" << *kv.get_from_snapshot("key", v0) 
              << ", v1 key=" << *kv.get_from_snapshot("key", v1) << "\n";
    return 0;
}
