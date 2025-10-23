// ============================================================
// File: LRU_V4_AtomicRead.cpp
// Description: Immutable-map swap for writes; reads use atomic_load on shared_ptr.
//   (Not a strict LRU under heavy concurrency; demonstrates lock-free reads.)
// Type note: keys/values are std::string; replace types to adapt.
// Build: g++ -std=c++17 -pthread LRU_V4_AtomicRead.cpp -o lru_v4 && ./lru_v4
// ============================================================
#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>
#include <optional>
#include <atomic>

class FastCache {
    using K=std::string; using V=std::string;
    std::shared_ptr<const std::unordered_map<K,V>> mapPtr;
public:
    FastCache(): mapPtr(std::make_shared<std::unordered_map<K,V>>()) {}
    void put(const K& k, const V& v){
        auto cur = std::atomic_load(&mapPtr);
        auto next = std::make_shared<std::unordered_map<K,V>>(*cur);
        (*next)[k]=v;
        std::atomic_store(&mapPtr, std::shared_ptr<const std::unordered_map<K,V>>(next));
    }
    std::optional<V> get(const K& k) const {
        auto cur = std::atomic_load(&mapPtr);
        auto it = cur->find(k); if(it==cur->end()) return std::nullopt; return it->second;
    }
};

int main(){ FastCache c; c.put("x","1"); std::cout<<c.get("x").value_or("?")<<"\n"; }
