#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <list>
#include <string>
#include <vector>

template <
    typename T,
    typename Hash = std::hash<T>
>
class HashSet {
private:
    using Element = T;
    using Bucket = std::list<Element>;

    std::vector<Bucket> table;
    Hash hasher;
    size_t num_buckets;

    size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(size_t initial_buckets = 101)
        : table(initial_buckets), hasher(), num_buckets(initial_buckets) {
    }

    bool contains(const T& element) const {
        size_t idx = getBucketIndex(element);
        const Bucket& bucket = table[idx];
        return std::find(bucket.begin(), bucket.end(), element) != bucket.end();
    }

    void insert(const T& element) {
        if (contains(element)) {
            return;
        }
        size_t idx = getBucketIndex(element);
        table[idx].push_back(element);
    }

    void remove(const T& element) {
        size_t idx = getBucketIndex(element);
        Bucket& bucket = table[idx];
        auto it = std::find(bucket.begin(), bucket.end(), element);
        if (it != bucket.end()) {
            bucket.erase(it);
        }
    }
};

int main() {
    HashSet<int> set;

    set.insert(10);
    set.insert(20);

    std::cout << "contains 10: " << set.contains(10) << "\n"; 
    std::cout << "contains 30: " << set.contains(30) << "\n";

    set.remove(10);
    std::cout << "contains 10 after remove: " << set.contains(10) << "\n";

    HashSet<std::string> words(11);
    words.insert("apple");
    words.insert("banan");
    std::cout << "contains apple: " << words.contains("apple") << "\n"; 

    return 0;
}