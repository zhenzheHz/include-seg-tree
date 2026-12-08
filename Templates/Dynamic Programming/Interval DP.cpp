// 合併石頭 (相鄰合併, 花費為區間和), O(n^3)
// dp[l][r] = min(dp[l][k] + dp[k+1][r]) + sum(l, r)
// Knuth 優化 O(n^2): k 只需枚舉 [opt[l][r-1], opt[l+1][r]]
int n, a[MAXN], pre[MAXN], dp[MAXN][MAXN];
int merge_stones() { // 1-based
    for(int i = 1; i <= n; i++) pre[i] = pre[i - 1] + a[i];
    for(int len = 2; len <= n; len++)
        for(int l = 1, r = len; r <= n; l++, r++) {
            dp[l][r] = INF;
            for(int k = l; k < r; k++)
                dp[l][r] = min(dp[l][r],
                               dp[l][k] + dp[k + 1][r]);
            dp[l][r] += pre[r] - pre[l - 1];
        }
    return dp[1][n];
}
