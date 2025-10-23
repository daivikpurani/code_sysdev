// ============================================================
// File: VersionedKV_SharedMutex.cpp
// Author: Daivik Purani
// Description:
//   Thread-safe versioned KV store using shared/exclusive locking.
//   - Readers (get/get_from_snapshot) use shared_lock where possible.
//   - Writers (put/snapshot) acquire unique_lock to modify state.
//   - snapshot() copies the current map while holding unique_lock to ensure consistency.
//   - Simple and robust; snapshot cost is O(N).
// 
// NOTE on types:
//   Uses std::string for keys/values. To change types, replace std::string with your types
//   and adjust the unordered_map and method signatures accordingly.
// 
// Build/Run:
//   g++ -std=c++17 -pthread VersionedKV_SharedMutex.cpp -o kv_shared && ./kv_shared
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <optional>
#include <shared_mutex>

class VersionedKV {
private:
    using Map = std::unordered_map<std::string, std::string>;
    Map current;
    std::vector<Map> snapshots;
    mutable std::shared_mutex mtx; // shared for readers, unique for writers

public:
    void put(const std::string& key, const std::string& value) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        current[key] = value;
    }

    std::optional<std::string> get(const std::string& key) const {
        std::shared_lock<std::shared_mutex> lock(mtx);
        auto it = current.find(key);
        if (it == current.end()) return std::nullopt;
        return it->second;
    }

    int snapshot() {
        std::unique_lock<std::shared_mutex> lock(mtx);
        snapshots.push_back(current); // full copy under exclusive lock
        return static_cast<int>(snapshots.size() - 1);
    }

    std::optional<std::string> get_from_snapshot(const std::string& key, int version_id) const {
        std::shared_lock<std::shared_mutex> lock(mtx);
        if (version_id < 0 || version_id >= static_cast<int>(snapshots.size())) return std::nullopt;
        const Map& m = snapshots[static_cast<size_t>(version_id)];
        auto it = m.find(key);
        if (it == m.end()) return std::nullopt;
        return it->second;
    }
};

int main() {
    VersionedKV kv;
    kv.put("x", "100");
    int v0 = kv.snapshot();
    kv.put("y", "200");
    int v1 = kv.snapshot();
    kv.put("x", "300");

    std::cout << "Latest x=" << *kv.get("x") << "\n";
    std::cout << "v0 x=" << *kv.get_from_snapshot("x", v0) << ", v1 x=" << *kv.get_from_snapshot("x", v1) << "\n";
    return 0;
}
