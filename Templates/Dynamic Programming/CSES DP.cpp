// CSES Problem Set: Dynamic Programming, MOD 1e9 + 7
// 其他地方已有: Coin Combinations (coin_ways), Book Shop
// (0-1 背包), Removal Game (score_game), Elevator Rides
// (elevator), LIS, Counting Tilings (tiling),
// Counting Numbers (Digit DP)
// Removing Digits: 每次減掉最大的那個位數, 貪心就是最佳
// Array Description: a[i] in [1, m], 相鄰差 <= 1, 0 = 未知
int array_desc(int m, const vector<int> &a) {
    vector<int> dp(m + 2), nd(m + 2);
    for(int v = 1; v <= m; v++) dp[v] = !a[0] || a[0] == v;
    for(int i = 1; i < (int)a.size(); i++) {
        fill(nd.begin(), nd.end(), 0);
        for(int v = 1; v <= m; v++) if(!a[i] || a[i] == v)
            nd[v] = (dp[v - 1] + dp[v] + dp[v + 1]) % MOD;
        swap(dp, nd);
    }
    int res = 0;
    for(int v = 1; v <= m; v++) res = (res + dp[v]) % MOD;
    return res;
}
// Counting Towers: 寬 2 高 n 的塔切成矩形的方法數
// a: 最上層兩格屬於同一塊, b: 分開. a' = 2a + b, b' = a + 4b
int towers(int n) {
    int a = 1, b = 1;
    for(int i = 2; i <= n; i++)
        tie(a, b) = make_pair((2 * a + b) % MOD,
                              (a + 4 * b) % MOD);
    return (a + b) % MOD;
}
// Edit Distance: 插入/刪除/取代各花 1
// dp[i][j]: s 前 i 個變成 t 前 j 個
int edit(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for(int i = 0; i <= n; i++) for(int j = 0; j <= m; j++) {
        if(!i || !j) { dp[i][j] = i + j; continue; }
        int same = s[i - 1] == t[j - 1];
        dp[i][j] = min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                        dp[i - 1][j - 1] + !same});
    }
    return dp[n][m];
}
// Rectangle Cutting: a x b 沿格線切成正方形的最少刀數, O(ab(a+b))
int rect_cut(int a, int b) {
    vector<vector<int>> dp(a + 1, vector<int>(b + 1, INF));
    for(int i = 1; i <= a; i++) for(int j = 1; j <= b; j++) {
        if(i == j) { dp[i][j] = 0; continue; }
        for(int k = 1; k < i; k++)
            dp[i][j] = min(dp[i][j],
                           dp[k][j] + dp[i - k][j] + 1);
        for(int k = 1; k < j; k++)
            dp[i][j] = min(dp[i][j],
                           dp[i][k] + dp[i][j - k] + 1);
    }
    return dp[a][b];
}
// Money Sums: 能湊出哪些總和, bitset O(n S / 64)
vector<int> money_sums(const vector<int> &x) {
    bitset<100001> bs; // 總和上限 + 1
    bs[0] = 1;
    for(int v : x) bs |= bs << v;
    vector<int> res;
    for(int s = 1; s < (int)bs.size(); s++)
        if(bs[s]) res.push_back(s);
    return res;
}
// Two Sets II: 1..n 分成和相等的兩組的方法數
// 固定 n 在第二組 -> 用 1..n-1 湊出 S/2 的方法數 (就不用除 2)
int two_sets(int n) {
    int S = n * (n + 1) / 2;
    if(S % 2) return 0;
    vector<int> dp(S / 2 + 1);
    dp[0] = 1;
    for(int i = 1; i < n; i++)
        for(int j = S / 2; j >= i; j--)
            dp[j] = (dp[j] + dp[j - i]) % MOD;
    return dp[S / 2];
}
// Projects: 區間 [l, r] 價值 p, 選不重疊 (端點也不能共用)
// 的區間, 最大總價值
// 依 r 排序, dp[i+1] = max(dp[i], p + dp[r < l 的區間個數])
int projects(vector<array<int, 3>> v) { // {l, r, p}
    sort(v.begin(), v.end(), [](auto &x, auto &y) {
        return x[1] < y[1];
    });
    int n = v.size();
    vector<int> dp(n + 1), R(n);
    for(int i = 0; i < n; i++) R[i] = v[i][1];
    for(int i = 0; i < n; i++) {
        int j = lower_bound(R.begin(), R.end(), v[i][0])
                - R.begin();
        dp[i + 1] = max(dp[i], dp[j] + v[i][2]);
    }
    return dp[n];
}
// Increasing Subsequence II: 嚴格遞增子序列 (非空) 的個數
// 離散化 + BIT: c[i] = 1 + sum(c[j] : j < i, a[j] < a[i])
int count_inc(const vector<int> &a) {
    vector<int> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int n = v.size(), res = 0;
    vector<int> bit(n + 1);
    for(int x : a) {
        auto it = lower_bound(v.begin(), v.end(), x);
        int k = it - v.begin() + 1; // BIT 1-based
        int c = 1;
        for(int i = k - 1; i > 0; i -= i & -i)
            c = (c + bit[i]) % MOD;
        res = (res + c) % MOD;
        for(int i = k; i <= n; i += i & -i)
            bit[i] = (bit[i] + c) % MOD;
    }
    return res;
}
// Minimal Grid Path: 字母格只能往右/下, 求字典序最小的路徑字串
// 一次處理一條對角線, 只留目前字串最小的格子, O(nm)
string min_path(const vector<string> &g) {
    int n = g.size(), m = g[0].size();
    string res(1, g[0][0]);
    vector<pair<int, int>> cur = {{0, 0}}, nxt;
    vector<vector<bool>> vis(n, vector<bool>(m));
    for(int d = 1; d <= n + m - 2; d++) {
        char best = CHAR_MAX;
        nxt.clear();
        for(auto [r, c] : cur)
            for(auto [x, y] : {pair{r + 1, c},
                               pair{r, c + 1}}) {
                if(x >= n || y >= m || vis[x][y]) continue;
                vis[x][y] = 1;
                if(g[x][y] < best)
                    best = g[x][y], nxt.clear();
                if(g[x][y] == best) nxt.push_back({x, y});
            }
        res += best, swap(cur, nxt);
    }
    return res;
}
