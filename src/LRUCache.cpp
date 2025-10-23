#include <functional>
#include <optional>
#include <shared_mutex>
#include <shared_mutex>
#include <thread>
#include <unordered_map>
#include <vector>

using namespace std;

template <typename K, typename V>

class LRUCache {
   private:
    static const int SHARD_COUNT = 10;
    static const int TOTAL_CAPACITY = 100;

   private:
    struct ListNode {
        K key;
        V value;
        ListNode* prev;
        ListNode* next;

        ListNode(K k, V v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    struct Shard {
        std::unordered_map<K, ListNode*> mp;
        ListNode* head;
        ListNode* tail;
        std::shared_mutex mtx;
        int capacity = TOTAL_CAPACITY / SHARD_COUNT;

        Shard(int capacity = TOTAL_CAPACITY / SHARD_COUNT) {
            head = new ListNode(K(), V());
            tail = new ListNode(K(), V());
            head->next = tail;
            tail->prev = head;
        }

        ~Shard() {
            delete head;
            delete tail;
        }
    };

    std::hash<K> hasher;
    std::vector<Shard> shards;

    int getHash(const K& key) { return hasher(key) % SHARD_COUNT; }

    void placeToFrontOfQueue(ListNode* curr, Shard& shard) {
        removefromList(curr);

        ListNode* head = shard.head;
        curr->next = head->next;
        head->next->prev = curr;

        curr->prev = head;
        head->next = curr;
    }

    Shard& getShard(const K& key) {
        int& keyHash = getHash(key);
        return shards[keyHash];
    }

    void removefromList(ListNode* curr, Shard& shard) {
        if (curr == nullptr || curr == shard.head || curr == shard.tail) return;
        curr->next->prev = curr->prev;
        curr->prev->next = curr->next;
    }

    void removeTail(Shard& shard) {
        ListNode* curr = shard.tail;
        if (curr == shard.head) return;

        ListNode* tail = shard.tail;
        ListNode* prev = tail->prev;

        tail->prev = prev->prev;
        prev->prev->next = tail;

        shard.mp.erase(prev->key);
        delete prev;
    }

   public:
    LRUCache(const int& total_capacity, const int& total_shards) {
        for (int i = 0; i < total_shards; i++) {
            shards.push_back(new Shard(total_capacity / total_shards));
        }
    }

    std::optional<V> get(const K& key) {
        Shard& shard = getShard(key);
        if (shard.mp.find(key) == shard.mp.end()) return std::nullopt;

        unique_lock<shared_mutex> lock(shard.mtx);

        ListNode* nodeptr = shard.mp[key];
        V& value = nodeptr->value;

        // push to front of queue
        placeToFrontOfQueue(nodeptr, shard);

        return value;
    }

    std::optional<bool> set(const K& key, const V& value) {
        Shard& shard = getShard(key);

        // check if limit reached
        if (shard.mp.size() > shard.capacity) {
            removeTail(shard);
        }

        ListNode* nodeptr = new ListNode(key, value);

        unique_lock<shared_mutex> lock(shard.mtx);

        shard.mp[key] = nodeptr;
        placeToFrontOfQueue(nodeptr, shard);

        return true;
    }

    void erase(const K& key) {
        Shard& shard = getShard(key);

        unique_lock<shared_mutex> lock(shard.mtx);
        auto it = shard.mp.find(key);
        if (it != shard.mp.end()) {
            ListNode* nodetodelete = it->second;
            removefromList(nodetodelete, shard);

            shard.mp.erase(key);

            delete nodetodelete;
        }
    }
};

/*
Take in the key and place in one of the shards
hasher to generate hashes

internally in each shard
    map<Key, Node*> sharded
    an internal list
        Head ptr, tail ptr
    shared_mutex for reads >>> writes
    capacity = totalcap/noofshards

get(key) return the value
    get the shard
    shared mutex
    return the value
    place the node to the front of the queue

set(key, value) return bool
    get the shard
    check if the cap has been reached
        evict from tail
    if exists
        remove from curr poistion and join neighbours
    place at the front
        and connect with head

erase(key)
    get the shard
    remove the node and join neighbours

*/
