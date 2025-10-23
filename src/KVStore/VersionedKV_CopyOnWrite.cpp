// ============================================================
// File: VersionedKV_CopyOnWrite.cpp
// Author: Daivik Purani
// Description:
//   Thread-safe versioned KV store using Copy-On-Write (COW) snapshots.
//   - The "current" state is a shared_ptr to an immutable map (const Map).
//   - put() clones the map, applies the change, and atomically swaps it in.
//   - snapshot() captures the current shared_ptr and stores it (O(1)).
//   - Reads are lock-free: they atomically load the shared_ptr and look up.
//   - Great for read-heavy workloads with frequent snapshots.
// 
// NOTE on types:
//   Uses std::string key/value. To change types, replace std::string accordingly and
//   update the Map typedef.
// 
// Build/Run (C++17):
//   g++ -std=c++17 -pthread VersionedKV_CopyOnWrite.cpp -o kv_cow && ./kv_cow
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <atomic>
#include <mutex>

using namespace std;

class VersionedKV {
private:
    using Map = std::unordered_map<std::string, std::string>;
    std::shared_ptr<const Map> current;               // immutable snapshot of current
    std::vector<std::shared_ptr<const Map>> versions; // stored snapshots
    mutable std::mutex snap_mtx; // protects versions vector append

    static std::shared_ptr<Map> clone_with_put(const std::shared_ptr<const Map>& base,
                                               const std::string& key,
                                               const std::string& value) {
        auto m = std::make_shared<Map>(*base);
        (*m)[key] = value;
        return m;
    }

public:
    VersionedKV() : current(std::make_shared<Map>()) {}

    void put(const std::string& key, const std::string& value) {
        // Atomically load current, clone, and store new
        auto cur = std::atomic_load(&current);
        auto next_mut = clone_with_put(cur, key, value);
        std::atomic_store(&current, std::shared_ptr<const Map>(next_mut));
    }

    std::optional<std::string> get(const std::string& key) const {
        auto cur = std::atomic_load(&current);
        auto it = cur->find(key);
        if (it == cur->end()) return std::nullopt;
        return it->second;
    }

    int snapshot() {
        auto cur = std::atomic_load(&current);
        std::lock_guard<std::mutex> lock(snap_mtx);
        versions.push_back(cur);
        return static_cast<int>(versions.size() - 1);
    }

    std::optional<std::string> get_from_snapshot(const std::string& key, int version_id) const {
        std::lock_guard<std::mutex> lock(snap_mtx);
        if (version_id < 0 || version_id >= static_cast<int>(versions.size())) return std::nullopt;
        auto snap = versions[static_cast<size_t>(version_id)];
        auto it = snap->find(key);
        if (it == snap->end()) return std::nullopt;
        return it->second;
    }
};

int main() {
    VersionedKV kv;
    kv.put("a", "1");
    int v0 = kv.snapshot(); // snapshot is O(1)
    kv.put("a", "2");
    int v1 = kv.snapshot();
    kv.put("b", "3");

    std::cout << "Latest a=" << *kv.get("a") << "\n";
    std::cout << "v0 a=" << *kv.get_from_snapshot("a", v0) 
              << ", v1 a=" << *kv.get_from_snapshot("a", v1) << "\n";
    return 0;
}
