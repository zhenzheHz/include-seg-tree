// dp[mask][v]: 從 0 出發走過 mask, 停在 v 的最小花費
// O(2^n n^2). 回傳走完全部點的最短路徑
// 要回到起點: 取 min(dp[full][v] + w[v][0])
int tsp(int n, const vector<vector<int>> &w) {
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;
    for(int mask = 1; mask < (1 << n); mask++)
        for(int u = 0; u < n; u++) if(dp[mask][u] < INF)
            for(int v = 0; v < n; v++) if(!(mask >> v & 1)) {
                int &x = dp[mask | 1 << v][v];
                x = min(x, dp[mask][u] + w[u][v]);
            }
    auto &last = dp[(1 << n) - 1];
    return *min_element(last.begin(), last.end());
}
