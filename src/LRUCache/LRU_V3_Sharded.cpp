// ============================================================
// File: LRU_V3_Sharded.cpp
// Description: Sharded LRU (multiple locks) for higher concurrency (string->string).
// Type note: to change types, replace std::string in K/V aliases.
// Build: g++ -std=c++17 -pthread LRU_V3_Sharded.cpp -o lru_v3 && ./lru_v3
// ============================================================
#include <iostream>
#include <unordered_map>
#include <list>
#include <vector>
#include <string>
#include <optional>
#include <mutex>
#include <functional>

class LRUShard {
    using K=std::string; using V=std::string;
    size_t cap; std::list<std::pair<K,V>> dll;
    std::unordered_map<K, std::list<std::pair<K,V>>::iterator> pos;
    std::mutex m;
    void touch(auto it){ dll.splice(dll.begin(), dll, it); }
public:
    explicit LRUShard(size_t c): cap(c) {}
    void put(const K& k, const V& v){
        std::lock_guard<std::mutex> lock(m);
        auto it=pos.find(k);
        if(it!=pos.end()){ it->second->second=v; touch(it->second); return; }
        dll.emplace_front(k,v); pos[k]=dll.begin();
        if(pos.size()>cap){ auto last=--dll.end(); pos.erase(last->first); dll.pop_back(); }
    }
    std::optional<V> get(const K& k){
        std::lock_guard<std::mutex> lock(m);
        auto it=pos.find(k); if(it==pos.end()) return std::nullopt; touch(it->second); return it->second->second;
    }
};

class LRU {
    using K=std::string; using V=std::string;
    std::vector<LRUShard> shards;
    std::hash<K> hasher;
    LRUShard& shardFor(const K& k){ return shards[hasher(k)%shards.size()]; }
public:
    LRU(size_t capacity, int shardCount): shards(shardCount, LRUShard(capacity/shardCount + 1)) {}
    void put(const K& k, const V& v){ shardFor(k).put(k,v); }
    std::optional<V> get(const K& k){ return shardFor(k).get(k); }
};

int main(){ LRU c(8,4); c.put("a","1"); c.put("b","2"); std::cout<<c.get("a").value_or("?")<<"\n"; }
