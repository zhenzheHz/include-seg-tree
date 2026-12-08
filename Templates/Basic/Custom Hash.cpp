// unordered_map 防卡 hash (splitmix64), 也能用 pair 當 key
// unordered_map<int, int, chash> mp; mp.reserve(1 << 20);
// unordered_set<pair<int, int>, chash> vis; (大座標走過的格子)
struct chash {
    static uint64_t sm(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t R = chrono::steady_clock::now()
                                  .time_since_epoch().count();
        return sm(x + R);
    }
    size_t operator()(pair<int, int> p) const {
        return (*this)((*this)(p.first) + p.second);
    }
};
// |x|, |y| <= 1e9 也可壓成一個數: (x + OFF) * 3e9 + (y + OFF)
