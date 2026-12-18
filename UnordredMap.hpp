#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cmath>

using namespace std;

template <typename Key, typename Value>
class Unordred_map {
private:

    long long bucketCount;
    vector<vector<pair<Key, Value>>> table;
    long long size_;

    long long getHash(const Key& key, long long currentBucketCount) const {
        long long hash = 0;
        for (long long i = 0; i < key.length(); ++i) {
            hash = hash * 31 + static_cast<unsigned char>(key[i]);
        }
        return static_cast<long long>(abs(fmod(static_cast<double>(hash), static_cast<double>(currentBucketCount))));
    }

    void rehash() {
        long long newBucketCount = bucketCount * 2;
        vector<vector<pair<Key, Value>>> newTable(newBucketCount);

        for (const auto& bucket : table) {
            for (const auto& pair : bucket) {
                long long newIndex = getHash(pair.first, newBucketCount);
                newTable[newIndex].push_back(pair);
            }
        }
        table = move(newTable);
        bucketCount = newBucketCount;
    }

public:

    Unordred_map() : bucketCount(8), size_(0) {
        table.resize(bucketCount);
    }


    ~Unordred_map() {
        clear();
    }

    void insert(const Key& key, const Value& value) {
        long long index = getHash(key, bucketCount);

        for (auto& pair : table[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }

        table[index].push_back({key, value});
        size_++;

        if (static_cast<double>(size_) / bucketCount > 1.0) {
            rehash();
        }
    }

    Value get(const Key& key) const {
        long long index = getHash(key, bucketCount);
        for (const auto& pair : table[index]) {
            if (pair.first == key) {
                return pair.second;
            }
        }
        throw out_of_range("ERROR.Key not found.");
    }

    void update(const Key& key, const Value& value) {
        long long index = getHash(key, bucketCount);
        for (auto& pair : table[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        throw out_of_range("ERROR.Key not found");
    }

    void remove(const Key& key) {
        long long index = getHash(key, bucketCount);
        auto& bucket = table[index];

        auto it = remove_if(bucket.begin(), bucket.end(),
            [&key](const pair<Key, Value>& p) { return p.first == key; });

        if (it != bucket.end()) {
            bucket.erase(it, bucket.end());
            size_--;
        } else {
            throw out_of_range("ERROR.Key not found.");
        }
    }


    bool contains(const Key& key) const {
        long long index = getHash(key, bucketCount);
        for (const auto& pair : table[index]) {
            if (pair.first == key) return true;
        }
        return false;
    }

    void clear() {
        for (auto& bucket : table) {
            bucket.clear();
        }
        size_ = 0;
    }

    long long size() const {
        return size_;
    }
};
