#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// Anti-hack hash map: unordered_map with a splitmix64 hash so adversarial inputs cannot
// force collisions. O(1) average. Use it wherever an unordered_map could be hacked.
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const { return splitmix64(x); }
};
template<class K, class V> using hash_map = unordered_map<K, V, custom_hash>;
