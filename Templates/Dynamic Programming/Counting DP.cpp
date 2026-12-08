// 以下答案皆 mod MOD (同 Combination, 1e9 + 7)
// 1. 硬幣 (可重複用) 湊出 x 的方法數
// 有序 (1+2 和 2+1 算不同): 外層 j 內層硬幣; 無序: 外層硬幣內層 j
int coin_ways(const vector<int> &coin, int x, bool ordered) {
    vector<int> dp(x + 1, 0);
    dp[0] = 1;
    if(ordered) {
        for(int j = 1; j <= x; j++)
            for(int c : coin)
                if(j >= c) dp[j] = (dp[j] + dp[j - c]) % MOD;
    } else {
        for(int c : coin)
            for(int j = c; j <= x; j++)
                dp[j] = (dp[j] + dp[j - c]) % MOD;
    }
    return dp[x];
}
// 2. 逆序數恰為 k 的 1..n 排列數, O(nk). 前綴和優化:
// 第 i 個數插入時可增加 0..i-1 個逆序, dp[j] = sum dp'[j-i+1..j]
int inv_perm(int n, int k) {
    vector<int> dp(k + 1, 0), pre(k + 2, 0);
    dp[0] = 1;
    for(int i = 1; i <= n; i++) {
        for(int j = 0; j <= k; j++)
            pre[j + 1] = (pre[j] + dp[j]) % MOD;
        for(int j = 0; j <= k; j++) {
            int lo = max<int>(0, j - i + 1);
            dp[j] = (pre[j + 1] - pre[lo] + MOD) % MOD;
        }
    }
    return dp[k];
}
// 3. H x W 網格從 (1,1) 只往右/下走到 (H,W),
// 避開 k 個障礙 (k 小)
// f[i] = 到第 i 個點且途中沒經過其他障礙的方法數, O(k^2)
// 需要 Combination, init(H + W)
int grid_paths(int H, int W, vector<pair<int, int>> bad) {
    sort(bad.begin(), bad.end()), bad.push_back({H, W});
    int k = bad.size();
    vector<int> f(k);
    for(int i = 0; i < k; i++) {
        auto [r, c] = bad[i];
        f[i] = C(r + c - 2, r - 1);
        for(int j = 0; j < i; j++) {
            auto [r2, c2] = bad[j];
            if(r2 > r || c2 > c) continue;
            int ways = C(r - r2 + c - c2, r - r2);
            f[i] = (f[i] - f[j] * ways % MOD + MOD) % MOD;
        }
    }
    return f[k - 1];
}
// 4. 1x2 骨牌鋪滿 n x m (n <= 10) 的方法數, O(nm 2^n)
// 處理格子 (i, j) 時 mask 第 i 位 = (i, j) 是否已被蓋住;
// 處理完後第 i 位改成表示 (i, j + 1)
int tiling(int n, int m) {
    vector<int> dp(1 << n, 0), nd(1 << n);
    dp[0] = 1;
    for(int j = 0; j < m; j++) for(int i = 0; i < n; i++) {
        fill(nd.begin(), nd.end(), 0);
        for(int mask = 0; mask < (1 << n); mask++) {
            int v = dp[mask];
            if(!v) continue;
            auto add = [&](int to) {
                nd[to] = (nd[to] + v) % MOD;
            };
            if(mask >> i & 1) { // 已被蓋住, 跳過
                add(mask ^ 1 << i);
                continue;
            }
            add(mask | 1 << i); // 橫放, 蓋到 (i, j + 1)
            if(i + 1 < n && !(mask >> (i + 1) & 1))
                add(mask | 1 << (i + 1)); // 直放
        }
        swap(dp, nd);
    }
    return dp[0];
}
// 5. 不同的子序列個數 (含空的), O(n)
// 加入 s[i]: 舊的每個子序列可接或不接 -> 2 dp, 但「上次 s[i] 出現前
// 的那些子序列 + s[i]」被算了兩次, 要扣掉 -> last[c] 記那時的 dp
// 值域大的陣列: last 改成 map
int distinct_subseq(const string &s) {
    int dp = 1;
    vector<int> last(256, 0);
    for(unsigned char ch : s) {
        int nd = (2 * dp - last[ch] + MOD) % MOD;
        last[ch] = dp, dp = nd;
    }
    return dp;
}
// 6. t 當作 s 的子序列出現幾次 (取的位置不同就算不同), O(|s||t|)
// dp[j] = 已配好 t 前 j 個字元的方法數, j 由大到小 (同 0-1 背包)
int count_subseq(const string &s, const string &t) {
    int m = t.size();
    vector<int> dp(m + 1, 0);
    dp[0] = 1;
    for(char ch : s)
        for(int j = m; j >= 1; j--)
            if(t[j - 1] == ch)
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
    return dp[m];
}
