// mod 2^61 - 1, get(l, r) 為 s[l..r] 的 hash (0-based)
// 一次比較撞到的機率約 n / 2^61; base 隨機, 特製測資卡不到
struct Hash {
    static constexpr int MOD = (1LL << 61) - 1;
    static inline const int B = chrono::steady_clock::now()
        .time_since_epoch().count() % (MOD - 1000) + 500;
    vector<int> h, pw;
    Hash(const string &s)
        : h(s.size() + 1), pw(s.size() + 1, 1) {
        for(int i = 0; i < (int)s.size(); i++)
            h[i + 1] = ((__int128)h[i] * B + s[i]) % MOD,
            pw[i + 1] = (__int128)pw[i] * B % MOD;
    }
    int get(int l, int r) {
        int x = (__int128)h[l] * pw[r - l + 1] % MOD;
        return (h[r + 1] - x + MOD) % MOD;
    }
};
