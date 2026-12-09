// 1. LCS 長度 + 還原一組, O(nm)
// dp[i][j] = s 前 i 個與 t 前 j 個的 LCS
// 兩個排列的 LCS: t 換成「在 s 中的位置」再求 LIS, O(n log n)
string lcs(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            dp[i][j] = s[i - 1] == t[j - 1] ? dp[i - 1][j - 1] + 1
                       : max(dp[i - 1][j], dp[i][j - 1]);
    string r;
    for(int i = n, j = m; i && j;) {
        if(s[i - 1] == t[j - 1]) r += s[i - 1], i--, j--;
        else if(dp[i - 1][j] >= dp[i][j - 1]) i--;
        else j--;
    }
    reverse(r.begin(), r.end());
    return r;
}
// 2. 編輯距離: 插入 / 刪除 / 取代 各花 1 (代價不同就改 +1)
int edit_dist(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for(int i = 0; i <= n; i++) dp[i][0] = i;
    for(int j = 0; j <= m; j++) dp[0][j] = j;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            dp[i][j] = min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                            dp[i - 1][j - 1] + (s[i - 1] != t[j - 1])});
    return dp[n][m];
}
// 3. 矩陣鏈乘: A_i 是 p[i-1] x p[i] (i = 1..n), 最少乘法次數, O(n^3)
// 同型: 凸多邊形三角剖分 (代價為三頂點的函數)、合併石頭
// 印括號: 另存 cut[i][j] = 最佳 k, 遞迴印 (i..k)(k+1..j)
int matrix_chain(const vector<int> &p) {
    int n = p.size() - 1;
    vector<vector<int>> dp(n + 2, vector<int>(n + 2));
    for(int len = 2; len <= n; len++)
        for(int i = 1, j = len; j <= n; i++, j++) {
            dp[i][j] = INF;
            for(int k = i; k < j; k++)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] +
                                             p[i - 1] * p[k] * p[j]);
        }
    return dp[1][n];
}
// 4. 最佳二元搜尋樹: key i (1..n) 被查 f[i] 次, 成本 = sum f[i] * 深度
// (根深度 1). dp[i][j] = min_r dp[i][r-1] + dp[r+1][j] + sum f[i..j]
// Knuth 優化: r 只試 [opt[i][j-1], opt[i+1][j]], O(n^2)
int optimal_bst(const vector<int> &f) { // f 為 1-based
    int n = f.size() - 1;
    vector<int> pre(n + 1);
    for(int i = 1; i <= n; i++) pre[i] = pre[i - 1] + f[i];
    vector<vector<int>> dp(n + 2, vector<int>(n + 2)),
        opt(n + 2, vector<int>(n + 2));
    for(int i = 1; i <= n; i++) dp[i][i] = f[i], opt[i][i] = i;
    for(int len = 2; len <= n; len++)
        for(int i = 1, j = len; j <= n; i++, j++) {
            dp[i][j] = INF;
            for(int r = opt[i][j - 1]; r <= opt[i + 1][j]; r++) {
                int v = (r > i ? dp[i][r - 1] : 0) +
                        (r < j ? dp[r + 1][j] : 0) + pre[j] - pre[i - 1];
                if(v < dp[i][j]) dp[i][j] = v, opt[i][j] = r;
            }
        }
    return dp[1][n];
}
// 5. 帶權區間排程: 閉區間 [l, r] 價值 w, 選互不重疊的, 最大總價值
// 依 r 排序, dp[i+1] = max(dp[i], w_i + dp[r < l_i 的區間數])
// 端點可以共用: lower_bound 的 key 改成 {l_i + 1, ...}
int weighted_interval(vector<array<int, 3>> a) { // {r, l, w}
    sort(a.begin(), a.end());
    int n = a.size();
    vector<int> dp(n + 1);
    for(int i = 0; i < n; i++) {
        int p = lower_bound(a.begin(), a.end(),
                            array<int, 3>{a[i][1], -INF, -INF}) - a.begin();
        dp[i + 1] = max(dp[i], a[i][2] + dp[p]);
    }
    return dp[n];
}
// 6. 丟雞蛋: k 顆蛋, n 層樓, 最壞情況最少要丟幾次
// f(k, m) = k 顆蛋丟 m 次最多能確定的樓層數
//         = f(k-1, m-1) + f(k, m-1) + 1 (破: 往下; 沒破: 往上)
int egg_drop(int k, int n) {
    if(n == 0) return 0;
    vector<int> f(k + 1);
    for(int m = 1;; m++) {
        for(int i = k; i >= 1; i--) f[i] = min(n, f[i] + f[i - 1] + 1);
        if(f[k] >= n) return m;
    }
}
