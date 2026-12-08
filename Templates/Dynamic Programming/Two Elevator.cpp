// 兩台電梯都在 F[0], 依序處理請求 F[1..n], 每次派一台過去
// 移動花費 f(a, b), 求最小總花費
// dp[i][j]: 處理完前 i 個, 一台在 F[i], 另一台在 F[j] (j < i)
// O(n^2)
int two_elevator(int n, const vector<int> &F,
                 function<int(int, int)> f) {
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, INF));
    dp[0][0] = 0;
    for(int i = 1; i <= n; i++)
        for(int j = 0; j < max<int>(i - 1, 1); j++) {
            int c = dp[i - 1][j];
            if(c == INF) continue;
            // 剛才那台接著去 F[i] / 另一台 (在 F[j]) 去 F[i]
            dp[i][j] = min(dp[i][j], c + f(F[i - 1], F[i]));
            int &o = dp[i][i - 1];
            o = min(o, c + f(F[j], F[i]));
        }
    return *min_element(dp[n].begin(), dp[n].end());
}
