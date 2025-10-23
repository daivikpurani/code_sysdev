// ============================================================
// File: LRU_V1_Single.cpp
// Description: Single-threaded LRU cache using list + unordered_map (string->string).
// Type note: swap `std::string` to change key/value types.
// Build: g++ -std=c++17 LRU_V1_Single.cpp -o lru_v1 && ./lru_v1
// ============================================================
#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <optional>

class LRU {
    using K=std::string; using V=std::string;
    size_t cap;
    std::list<std::pair<K,V>> dll;
    std::unordered_map<K, std::list<std::pair<K,V>>::iterator> pos;
    void touch(auto it){ dll.splice(dll.begin(), dll, it); }
public:
    explicit LRU(size_t c): cap(c) {}
    void put(const K& k, const V& v){
        auto it=pos.find(k);
        if(it!=pos.end()){ it->second->second=v; touch(it->second); return; }
        dll.emplace_front(k,v); pos[k]=dll.begin();
        if(pos.size()>cap){ auto last=--dll.end(); pos.erase(last->first); dll.pop_back(); }
    }
    std::optional<V> get(const K& k){
        auto it=pos.find(k); if(it==pos.end()) return std::nullopt; touch(it->second); return it->second->second;
    }
};

int main(){ LRU c(2); c.put("a","1"); c.put("b","2"); std::cout<<*c.get("a")<<"\n"; c.put("c","3"); std::cout<<(c.get("b")?"found":"miss")<<"\n"; }
