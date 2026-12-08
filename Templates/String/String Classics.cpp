// 需要 KMP 的 prefix() 和 manacher()
// 1. 最長回文子字串, 回傳 {起點, 長度}
// 回文子字串個數 = sum(d[i] / 2)
pair<int, int> longest_pal(const string &s) {
    vector<int> d = manacher(s);
    int best = 0, st = 0;
    for(int i = 0; i < (int)d.size(); i++) if(d[i] - 1 > best)
        best = d[i] - 1, st = (i - d[i] + 1) / 2;
    return {st, best};
}
// 2. 最長回文子序列, O(n^2). 最少插入幾個字元變回文 = n - LPS
int lps(const string &s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(n));
    for(int l = n - 1; l >= 0; l--) {
        dp[l][l] = 1;
        for(int r = l + 1; r < n; r++)
            dp[l][r] = s[l] == s[r] ? dp[l + 1][r - 1] + 2
                       : max(dp[l + 1][r], dp[l][r - 1]);
    }
    return dp[0][n - 1];
}
// 3. 切成最少段回文 (段數 - 1 = 刀數), O(n^2)
int min_pal_cut(const string &s) {
    int n = s.size();
    vector<vector<bool>> pal(n, vector<bool>(n));
    vector<int> dp(n + 1, INF);
    dp[0] = 0;
    for(int r = 0; r < n; r++) for(int l = r; l >= 0; l--) {
        pal[l][r] = s[l] == s[r] &&
                    (r - l < 2 || pal[l + 1][r - 1]);
        if(pal[l][r]) dp[r + 1] = min(dp[r + 1], dp[l] + 1);
    }
    return dp[n];
}
// 4. 在前面補最少幾個字元變回文 = n - 最長回文前綴
int add_front(const string &s) {
    string t = s + '#' + string(s.rbegin(), s.rend());
    return s.size() - prefix(t).back();
}
// 5. 週期 p: s[i] = s[i + p] <=> 長 n - p 的前綴 = 後綴
// 最小週期 p = n - pi[n-1]; n % p == 0 時 s 是某字串重複 n / p 次
// 所有週期 (由小到大): 沿 border 鏈 k = pi[n-1], pi[k-1], ...
vector<int> periods(const string &s) {
    int n = s.size();
    vector<int> pi = prefix(s), res;
    for(int k = pi[n - 1]; k > 0; k = pi[k - 1])
        res.push_back(n - k);
    res.push_back(n);
    return res;
}
// 6. cnt[k] = 長度 k 的前綴在 s 中出現幾次 (k >= 1)
vector<int> prefix_occ(const string &s) {
    int n = s.size();
    vector<int> pi = prefix(s), cnt(n + 1);
    for(int i = 0; i < n; i++) cnt[pi[i]]++;
    for(int k = n; k > 0; k--) cnt[pi[k - 1]] += cnt[k];
    for(int k = 0; k <= n; k++) cnt[k]++;
    return cnt;
}
