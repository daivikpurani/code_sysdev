// ============================================================
// File: LRU_V2_Mutex.cpp
// Description: Thread-safe (single mutex) LRU cache (string->string).
// Type note: replace std::string types to adapt.
// Build: g++ -std=c++17 -pthread LRU_V2_Mutex.cpp -o lru_v2 && ./lru_v2
// ============================================================
#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <optional>
#include <mutex>

class LRU {
    using K=std::string; using V=std::string;
    size_t cap; std::list<std::pair<K,V>> dll;
    std::unordered_map<K, std::list<std::pair<K,V>>::iterator> pos;
    std::mutex m;
    void touch(auto it){ dll.splice(dll.begin(), dll, it); }
public:
    explicit LRU(size_t c): cap(c) {}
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

int main(){ LRU c(2); c.put("a","1"); c.put("b","2"); std::cout<<*c.get("a")<<"\n"; c.put("c","3"); std::cout<<(c.get("b")?"found":"miss")<<"\n"; }
