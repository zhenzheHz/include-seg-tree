// AtCoder Educational DP Contest (atcoder.jp/contests/dp)
// MOD = 1e9 + 7. 其他地方已有: D 背包, F LCS (lcs_lex),
// K Stones (calc_win), L Deque (score_game), N Slimes
// (Interval DP), S Digit Sum (Digit DP), U Grouping
// (min_groups), Y Grid 2 (grid_paths), R Walk (Matrix Power)
// E. 背包 W 很大 (1e9) 但價值總和小: dp[v] = 湊出價值 v 的最小重量
int knap_big_w(int W, const vector<int> &w,
               const vector<int> &v) {
    int V = 0, res = 0;
    for(int x : v) V += x;
    vector<int> dp(V + 1, INF);
    dp[0] = 0;
    for(int i = 0; i < (int)w.size(); i++)
        for(int j = V; j >= v[i]; j--)
            dp[j] = min(dp[j], dp[j - v[i]] + w[i]);
    for(int j = 0; j <= V; j++) if(dp[j] <= W) res = j;
    return res;
}
// G. DAG 最長路 (邊數), 拓撲序 DP, 0-based
int longest_path(int n, const vector<vector<int>> &g) {
    vector<int> deg(n), dp(n), q;
    for(auto &v : g) for(int x : v) deg[x]++;
    for(int i = 0; i < n; i++) if(!deg[i]) q.push_back(i);
    for(int i = 0; i < (int)q.size(); i++) {
        int cur = q[i];
        for(int nxt : g[cur]) {
            dp[nxt] = max(dp[nxt], dp[cur] + 1);
            if(!--deg[nxt]) q.push_back(nxt);
        }
    }
    return *max_element(dp.begin(), dp.end());
}
// I. 第 i 枚硬幣正面機率 p[i], 求正面比反面多的機率. dp[j]: j 個正面
double coins(const vector<double> &p) {
    int n = p.size();
    vector<double> dp(n + 1);
    dp[0] = 1;
    for(int i = 0; i < n; i++)
        for(int j = i + 1; j >= 0; j--)
            dp[j] = dp[j] * (1 - p[i])
                    + (j ? dp[j - 1] * p[i] : 0);
    double res = 0;
    for(int j = n / 2 + 1; j <= n; j++) res += dp[j];
    return res;
}
// J. n 盤壽司各 1~3 個, 每次隨機選一盤吃一個 (空盤也算), 期望次數
// E(a,b,c): 剩 1/2/3 個的盤數. 先把「選到空盤 -> 自己」移項消掉:
// E = (n + a E(a-1,b,c) + b E(a+1,b-1,c) + c E(a,b+1,c-1))
//     / (a + b + c)
// 依 c, b, a 由小到大算. n = 300 時約 27M 個 double
double sushi(int n, int c1, int c2, int c3) {
    int N = n + 1;
    vector<double> E(N * N * N);
    auto id = [&](int a, int b, int c) {
        return (a * N + b) * N + c;
    };
    for(int c = 0; c <= n; c++)
    for(int b = 0; b + c <= n; b++)
        for(int a = 0; a + b + c <= n; a++) {
            if(!a && !b && !c) continue;
            double s = n;
            if(a) s += a * E[id(a - 1, b, c)];
            if(b) s += b * E[id(a + 1, b - 1, c)];
            if(c) s += c * E[id(a, b + 1, c - 1)];
            E[id(a, b, c)] = s / (a + b + c);
        }
    return E[id(c1, c2, c3)];
}
// M. K 顆糖分給 n 人, 第 i 人拿 0..a[i] 顆, 方法數. 前綴和 O(nK)
int candies(int K, const vector<int> &a) {
    vector<int> dp(K + 1), pre(K + 2);
    dp[0] = 1;
    for(int x : a) {
        for(int j = 0; j <= K; j++)
            pre[j + 1] = (pre[j] + dp[j]) % MOD;
        for(int j = 0; j <= K; j++) {
            int lo = max<int>(0, j - x);
            dp[j] = (pre[j + 1] - pre[lo] + MOD) % MOD;
        }
    }
    return dp[K];
}
// O. n 男 n 女, ok[i][j] = 可配對, 完美匹配數, O(2^n n)
// dp[mask]: 前 popcount(mask) 個男生配完, 女生用掉 mask
int matching(int n, const vector<vector<int>> &ok) {
    vector<int> dp(1 << n);
    dp[0] = 1;
    for(int mask = 0; mask < (1 << n); mask++) if(dp[mask]) {
        int i = __builtin_popcountll(mask);
        for(int j = 0; j < n; j++) {
            if((mask >> j & 1) || !ok[i][j]) continue;
            int &x = dp[mask | 1 << j];
            x = (x + dp[mask]) % MOD;
        }
    }
    return dp[(1 << n) - 1];
}
// P. 樹上每點塗黑或白, 黑點不相鄰, 方法數. 答案 f[1][0] + f[1][1]
// f[v][0] = prod(f[c][0] + f[c][1]), f[v][1] = prod f[c][0]
vector<int> g[MAXN];
int f[MAXN][2];
void color(int cur, int from) {
    f[cur][0] = f[cur][1] = 1;
    for(int nxt : g[cur]) if(nxt != from) {
        color(nxt, cur);
        f[cur][0] = f[cur][0] * (f[nxt][0] + f[nxt][1]) % MOD;
        f[cur][1] = f[cur][1] * f[nxt][0] % MOD;
    }
}
// Q. 選 h 嚴格遞增的子序列, 使 a 的總和最大
// (h 為 1..n, 否則先離散化). O(n log n)
// dp[i] = a[i] + max(dp[j] : h[j] < h[i]), BIT 前綴 max
int flowers(const vector<int> &h, const vector<int> &a) {
    int n = h.size(), res = 0;
    vector<int> bit(n + 1);
    for(int i = 0; i < n; i++) {
        int best = 0;
        for(int x = h[i] - 1; x > 0; x -= x & -x)
            best = max(best, bit[x]);
        best += a[i], res = max(res, best);
        for(int x = h[i]; x <= n; x += x & -x)
            bit[x] = max(bit[x], best);
    }
    return res;
}
// T. s 長 n-1, 由 '<' '>' 組成,
// 求 1..n 的排列 p 滿足 p[i] s[i] p[i+1] 的個數
// dp[j]: 前 i+1 個數, 最後一個是其中第 j 小 (0-based), O(n^2)
// '<': 新 dp[j] = sum(dp[k], k < j); '>': sum(dp[k], k >= j)
int perm_count(const string &s) {
    int n = s.size() + 1, res = 0;
    vector<int> dp = {1}, pre;
    for(int i = 1; i < n; i++) {
        pre.assign(i + 1, 0);
        for(int k = 0; k < i; k++)
            pre[k + 1] = (pre[k] + dp[k]) % MOD;
        dp.assign(i + 1, 0);
        for(int j = 0; j <= i; j++)
            dp[j] = s[i - 1] == '<' ? pre[j]
                    : (pre[i] - pre[j] + MOD) % MOD;
    }
    for(int x : dp) res = (res + x) % MOD;
    return res;
}
// V. 換根: 對每個點 v, 含 v 的連通點集數 mod M
// (M 不一定是質數, 不能除)
// down[v] = prod(down[c] + 1); up[v] = 父親那一側的方法數
// up[c] = (up[v] + 1) * 其他兄弟的 (down + 1),
// 用前後綴乘積避免除法
// 呼叫: dfs_down(1, 0), up[1] = 0, dfs_up(1, 0), 答案 ans[v]
int M, down[MAXN], up[MAXN], ans[MAXN];
void dfs_down(int cur, int from) {
    down[cur] = 1;
    for(int nxt : g[cur]) if(nxt != from) {
        dfs_down(nxt, cur);
        down[cur] = down[cur] * (down[nxt] + 1) % M;
    }
}
void dfs_up(int cur, int from) {
    vector<int> ch;
    for(int nxt : g[cur]) if(nxt != from) ch.push_back(nxt);
    int k = ch.size(), pre = (up[cur] + 1) % M;
    vector<int> suf(k + 1, 1);
    for(int i = k - 1; i >= 0; i--)
        suf[i] = suf[i + 1] * (down[ch[i]] + 1) % M;
    ans[cur] = pre * suf[0] % M;
    for(int i = 0; i < k; i++) {
        up[ch[i]] = pre * suf[i + 1] % M;
        pre = pre * (down[ch[i]] + 1) % M;
    }
    for(int nxt : ch) dfs_up(nxt, cur);
}
// W. 長 n 的 01 字串, 區間 (l, r, a): [l, r] 中有 1
// 就得 a 分 (可負)
// dp[j] = 最後一個 1 在 j 的最佳分數 (j = 0: 沒有 1). 走到 i 時:
// dp[i] = max(dp[0..i-1]), 再把右端點為 i 的區間加到 dp[l..i]
// 線段樹區間加 + 區間 max (標記永久化, 不用下推), 陣列要先清 0
int mx[MAXN * 4], lz[MAXN * 4];
void add(int o, int l, int r, int ql, int qr, int v) {
    if(qr < l || r < ql) return;
    if(ql <= l && r <= qr)
        return mx[o] += v, lz[o] += v, void();
    int mid = (l + r) / 2;
    add(o * 2, l, mid, ql, qr, v);
    add(o * 2 + 1, mid + 1, r, ql, qr, v);
    mx[o] = max(mx[o * 2], mx[o * 2 + 1]) + lz[o];
}
int qmax(int o, int l, int r, int ql, int qr) {
    if(qr < l || r < ql) return -INF;
    if(ql <= l && r <= qr) return mx[o];
    int mid = (l + r) / 2;
    return max(qmax(o * 2, l, mid, ql, qr),
               qmax(o * 2 + 1, mid + 1, r, ql, qr)) + lz[o];
}
// iv = {l, r, a}, 1-based
int intervals(int n, const vector<array<int, 3>> &iv) {
    vector<vector<pair<int, int>>> at(n + 1);
    for(auto [l, r, a] : iv) at[r].push_back({l, a});
    for(int i = 1; i <= n; i++) {
        add(1, 0, n, i, i, qmax(1, 0, n, 0, i - 1));
        for(auto [l, a] : at[i]) add(1, 0, n, l, i, a);
    }
    return qmax(1, 0, n, 0, n);
}
// X. 方塊 (w, s, v) 疊成塔, 每塊上方總重 <= s, 最大化 v 總和
// 交換論證: 由上往下依 s + w 遞增, 再 0-1 背包 dp[上方總重]
int tower(vector<array<int, 3>> b) {
    sort(b.begin(), b.end(), [](auto &x, auto &y) {
        return x[0] + x[1] < y[0] + y[1];
    });
    int S = 0;
    for(auto &x : b) S = max(S, x[0] + x[1]);
    vector<int> dp(S + 1, -INF);
    dp[0] = 0;
    for(auto [w, s, v] : b)
        for(int t = s; t >= 0; t--) if(dp[t] > -INF)
            dp[t + w] = max(dp[t + w], dp[t] + v);
    return *max_element(dp.begin(), dp.end());
}
// Z. 斜率優化: dp[i] = min(dp[j] + (h[i] - h[j])^2) + C
// = h[i]^2 + C + min(-2h[j] * h[i] + dp[j] + h[j]^2)
// -> 每個 j 是一條直線, 查 x = h[i] 的最小值
// 需要 LineContainer (求 max, 所以斜率和截距都取負)
int frog3(const vector<int> &h, int C) {
    int n = h.size();
    vector<int> dp(n);
    LineContainer lc;
    lc.add(2 * h[0], -h[0] * h[0]);
    for(int i = 1; i < n; i++) {
        dp[i] = h[i] * h[i] + C - lc.query(h[i]);
        lc.add(2 * h[i], -(dp[i] + h[i] * h[i]));
    }
    return dp[n - 1];
}
