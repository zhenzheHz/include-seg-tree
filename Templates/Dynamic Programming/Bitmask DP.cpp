// 位元: mask >> i & 1 (第 i 個在不在), mask | 1 << i (加入)
// mask ^ 1 << i (移除), mask & -mask (最低位)
// __builtin_ctzll (最低位編號), __builtin_popcountll (幾個 1)
// 全集 (1 << n) - 1
// 枚舉 mask 的非空子集: for(s = mask; s; s = (s - 1) & mask)
// 什麼時候用: n <= 20 且要記「哪些已經用過/選過」-> 狀態放 mask
// 只記集合: dp[mask], O(2^n n)
// 跟順序/最後一個有關: dp[mask][last], O(2^n n^2) (見 TSP)
// 分組枚舉子集: O(3^n), n <= 15
// 轉移通常是「從 mask 往 mask | 1 << j 推」, mask 由小到大就對了
// 1. 電梯載重 (CSES Elevator Rides): n <= 20 人, 重 w[i] <= x
// 電梯載重上限 x, 求最少趟數. O(2^n n)
// dp[mask] = {趟數, 最後一趟目前重量}, pair 越小越好
int elevator(int n, int x, const vector<int> &w) {
    vector<pair<int, int>> dp(1 << n, {INF, INF});
    dp[0] = {1, 0};
    for(int mask = 1; mask < (1 << n); mask++)
        for(int i = 0; i < n; i++) if(mask >> i & 1) {
            auto [c, last] = dp[mask ^ 1 << i];
            if(last + w[i] <= x) last += w[i];
            else c++, last = w[i];
            dp[mask] = min(dp[mask], {c, last});
        }
    return dp[(1 << n) - 1].first;
}
// 2. 指派: n 人 n 件工作, c[i][j] = 人 i 做工作 j 的成本, 最小總和
// dp[mask]: 前 popcount(mask) 個人做完 mask 的工作. O(2^n n)
int assign(int n, const vector<vector<int>> &c) {
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for(int mask = 0; mask < (1 << n); mask++) {
        if(dp[mask] == INF) continue;
        int i = __builtin_popcountll(mask);
        for(int j = 0; j < n; j++) if(!(mask >> j & 1)) {
            int &x = dp[mask | 1 << j];
            x = min(x, dp[mask] + c[i][j]);
        }
    }
    return dp[(1 << n) - 1];
}
// 3. 子集枚舉 O(3^n): 分成最少組, ok[sub] = sub 能否當一組
// 只枚舉含 mask 最低位的 sub, 避免同一種分法重複算
int min_groups(int n, const vector<bool> &ok) {
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for(int mask = 1; mask < (1 << n); mask++) {
        int low = mask & -mask;
        for(int sub = mask; sub; sub = (sub - 1) & mask)
            if((sub & low) && ok[sub] && dp[mask ^ sub] < INF)
                dp[mask] = min(dp[mask], dp[mask ^ sub] + 1);
    }
    return dp[(1 << n) - 1];
}
// 4. 走過所有點的最短路 / 路徑數: 見 TSP, dp[mask][v]
// 色數 (最少幾種顏色使相鄰不同色): 3 的 ok[sub] = sub 是獨立集
// 5. 一般圖最小權完美匹配 (n <= 20 且為偶數), O(2^n n)
// 每次固定配「編號最小、還沒配的點」i, 只枚舉它的對象 j,
// 這樣同一種配法只會被算一次 (否則會差 (n/2)! 倍)
int pair_up(int n, const vector<vector<int>> &c) {
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for(int mask = 0; mask < (1 << n) - 1; mask++) {
        if(dp[mask] == INF) continue;
        int i = __builtin_ctzll(~mask);
        for(int j = i + 1; j < n; j++) if(!(mask >> j & 1)) {
            int &x = dp[mask | 1 << i | 1 << j];
            x = min(x, dp[mask] + c[i][j]);
        }
    }
    return dp[(1 << n) - 1];
}
// 6. 集合覆蓋: n <= 20 個元素, 方案 i 蓋住 s[i] (mask), 花 c[i]
// 蓋住全部的最小花費 (蓋到重複沒關係), O(2^n m)
// dp[mask] = 目前蓋住的恰好是 mask 的最小花費
int set_cover(int n, const vector<int> &s,
              const vector<int> &c) {
    vector<int> dp(1 << n, INF);
    dp[0] = 0;
    for(int mask = 0; mask < (1 << n); mask++) {
        if(dp[mask] == INF) continue;
        for(int i = 0; i < (int)s.size(); i++) {
            int &x = dp[mask | s[i]];
            x = min(x, dp[mask] + c[i]);
        }
    }
    return dp[(1 << n) - 1];
}
// 7. 棋盤逐列 (玉米田): n 列 m 行 (m <= 12)
// g[i] = 第 i 列能放的格子 (mask)
// 放任意個 (可 0 個), 上下左右都不相鄰的方法數 mod MOD
// 一列的狀態 S: S & (S << 1) == 0 (左右不相鄰) 且 S 在 g[i] 內
// 上下列 S, T: S & T == 0. 合法的 S 很少 (m = 12 只有 377 個)
// 變形: 要看上兩列 (炮兵陣地) -> dp[S][T] 記最後兩列
int fields(int n, int m, const vector<int> &g) {
    vector<int> ok, dp(1 << m, 0), nd(1 << m);
    for(int S = 0; S < (1 << m); S++)
        if(!(S & S << 1)) ok.push_back(S);
    dp[0] = 1;
    for(int i = 0; i < n; i++) {
        fill(nd.begin(), nd.end(), 0);
        for(int S : ok) if((S & g[i]) == S)
            for(int T : ok) if(!(S & T) && dp[T])
                nd[S] = (nd[S] + dp[T]) % MOD;
        swap(dp, nd);
    }
    int res = 0;
    for(int S : ok) res = (res + dp[S]) % MOD;
    return res;
}
// 8. 最短超字串: 含所有 s[i] 當子字串的最短長度 (n <= 15)
// 先刪掉重複的、和是別人子字串的. ov[i][j] = s[i] 的後綴等於 s[j]
// 的前綴的最長長度. 接著同 TSP: dp[mask][last], 接上 j 多
// |s[j]| - ov[last][j] 個字元. 要輸出字串就記 from 回溯
int superstring(vector<string> s) {
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    vector<string> t;
    for(auto &a : s) {
        bool in = false;
        for(auto &b : s)
            if(a != b && b.find(a) != string::npos) in = true;
        if(!in) t.push_back(a);
    }
    int n = t.size();
    vector<vector<int>> ov(n, vector<int>(n, 0));
    for(int i = 0; i < n; i++) for(int j = 0; j < n; j++) {
        if(i == j) continue;
        int a = t[i].size(), b = t[j].size();
        for(int k = min(a, b); k > 0; k--)
            if(t[i].compare(a - k, k, t[j], 0, k) == 0) {
                ov[i][j] = k;
                break;
            }
    }
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    for(int i = 0; i < n; i++) dp[1 << i][i] = t[i].size();
    for(int mask = 1; mask < (1 << n); mask++)
        for(int u = 0; u < n; u++) if(dp[mask][u] < INF)
            for(int v = 0; v < n; v++) if(!(mask >> v & 1)) {
                int &x = dp[mask | 1 << v][v];
                int add = t[v].size() - ov[u][v];
                x = min(x, dp[mask][u] + add);
            }
    auto &last = dp[(1 << n) - 1];
    return n ? *min_element(last.begin(), last.end()) : 0;
}
