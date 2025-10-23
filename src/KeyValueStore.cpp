#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

int SHARD_COUNT = 8;
template <typename K, typename V>

class KeyValueStore {
   private:
    struct Shard {
        mutable shared_mutex mtx;
        unordered_map<K, V> mp;
    };

    vector<Shard> shards;
    hash<K> hasher;

    int getShardIdx(const K& key) const { return hasher(key) % SHARD_COUNT; }

    Shard& getShard(const K& key) {
        int shardIdx = getShardIdx(key);
        Shard& shard = shards[shardIdx];
        return shard;
    }

    void snapshot(const string& filename) {
        vector<pair<K, V>> snapshotVector;
        for (const Shard& shard : shards) {
            shared_lock<shared_mutex> lock(shard.mtx);

            for (const pair(K, V) & keyValuePair : shard.mp) {
                snapshotVector.push_back({keyValuePair});
            }
        }

        // write to a file
        ofstream out(filename);
        for (const auto& keyValuePair : snapshotVector) {
            out << keyValuePair.first << "=" << keyValuePair.second << "\n";
        }
    }

    void reloadSnapShot(const string& filename) {
        // load file
        ifstream infile(filename);
        vector<pair<K, V>> snapshotVector;

        string line = "";
        string key, value;
        // read file line by line
        while (getline(infile, line)) {
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                key = line.substr(0, pos);
                value = line.substr(pos + 1);

                // put into the in memory
                snapshotVector.push_back({K, V});
            }
        }

        for(const pair<K,V>& keyValuePair: snapshotVector){
            // find the shard
            Shard& shard = getShard(keyValuePair.first);
            // acquire the correct shard mtx
            unique_lock<shared_mutex> lock(shard.mtx);
            //  write to the shard
            shard.mp[keyValuePair.first] = keyValuePair.second;
        }

        
    }

   public:
    KeyValueStore() : shards(SHARD_COUNT) {};

    void put(const K& key, const V& value) {
        Shard& shard = getShard(key);

        unique_lock<shared_mutex> lock(shard.mtx);
        shard.mp[key] = value;
    }

    optional<V> get(const K& key) {
        // get a reference to the shard
        Shard& shard = getShard(key);

        shared_lock<shared_mutex> lock(shard.mtx);

        // access the map in the shard
        auto itr = shard.mp.find(key);
        if (itr == shard.mp.end())
            return nullopt;
        else
            return itr->second;
    }

    bool erase(const K& key) {
        Shard& shard = getShard(key);
        unique_lock<shared_mutex> lock(shard.mtx);

        return shard.mp.erase(key) > 0;
    }
};
