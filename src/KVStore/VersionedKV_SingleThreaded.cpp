// ============================================================
// File: VersionedKV_SingleThreaded.cpp
// Author: Daivik Purani
// Description:
//   Single-threaded snapshot/versioned key-value store using std::unordered_map<std::string, std::string>.
//   - Operations: put(key, val), get(key), snapshot() -> version_id, get_from_snapshot(key, version_id).
//   - Each snapshot captures a full copy of the map at that moment (O(N) per snapshot).
//   - No concurrency. This is the baseline for correctness and API shape.
// 
// NOTE on types:
//   This file uses std::string keys and values. To change types, replace
//   `std::string` with your desired types consistently across the class.
//   (e.g., std::unordered_map<MyKey, MyValue> and function signatures.)
// 
// Build/Run:
//   g++ -std=c++17 VersionedKV_SingleThreaded.cpp -o kv_single && ./kv_single
// ============================================================

#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <optional>

class VersionedKV {
private:
    using Map = std::unordered_map<std::string, std::string>;
    Map current;
    std::vector<Map> snapshots; // version_id is index in this vector

public:
    void put(const std::string& key, const std::string& value) {
        current[key] = value;
    }

    std::optional<std::string> get(const std::string& key) const {
        auto it = current.find(key);
        if (it == current.end()) return std::nullopt;
        return it->second;
    }

    // Capture a full copy of current map; returns version id
    int snapshot() {
        snapshots.push_back(current);
        return static_cast<int>(snapshots.size() - 1);
    }

    std::optional<std::string> get_from_snapshot(const std::string& key, int version_id) const {
        if (version_id < 0 || version_id >= static_cast<int>(snapshots.size())) return std::nullopt;
        const Map& m = snapshots[static_cast<size_t>(version_id)];
        auto it = m.find(key);
        if (it == m.end()) return std::nullopt;
        return it->second;
    }
};

int main() {
    VersionedKV kv;
    kv.put("a", "1");
    kv.put("b", "2");
    int v0 = kv.snapshot(); // {a:1, b:2}
    kv.put("a", "10");
    int v1 = kv.snapshot(); // {a:10, b:2}
    kv.put("c", "3");

    std::cout << "Latest a=" << *kv.get("a") << "\n"; // 10
    std::cout << "v0 a=" << *kv.get_from_snapshot("a", v0) << ", v1 a=" << *kv.get_from_snapshot("a", v1) << "\n";
    std::cout << "v0 c exists? " << (kv.get_from_snapshot("c", v0).has_value() ? "yes" : "no") << "\n";
    return 0;
}
