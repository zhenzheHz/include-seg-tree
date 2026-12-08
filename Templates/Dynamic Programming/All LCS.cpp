// 列出所有相異 LCS (字典序由小到大, 數量可能指數級), 小寫字母
// dp[i][j] = LCS(s[i..], t[j..])
// ns[i][c] = s 中 >= i 的第一個 c 的位置 (無則 n), nt 同理
int n, m, dp[MAXN][MAXN], ns[MAXN][26], nt[MAXN][26];
string s, t, cur; vector<string> res;
void go(int i, int j) {
    if((int)cur.size() == dp[0][0]) return res.push_back(cur);
    for(int c = 0; c < 26; c++) {
        int x = ns[i][c], y = nt[j][c];
        if(x >= n || y >= m) continue;
        if(dp[x][y] != dp[0][0] - (int)cur.size()) continue;
        cur += char('a' + c);
        go(x + 1, y + 1), cur.pop_back();
    }
}
void all_lcs() {
    n = s.size(), m = t.size();
    for(int c = 0; c < 26; c++) {
        ns[n][c] = n, nt[m][c] = m;
        for(int i = n - 1; i >= 0; i--)
            ns[i][c] = s[i] - 'a' == c ? i : ns[i + 1][c];
        for(int j = m - 1; j >= 0; j--)
            nt[j][c] = t[j] - 'a' == c ? j : nt[j + 1][c];
    }
    for(int i = 0; i <= n; i++) dp[i][m] = 0;
    for(int j = 0; j <= m; j++) dp[n][j] = 0;
    for(int i = n - 1; i >= 0; i--)
        for(int j = m - 1; j >= 0; j--)
            if(s[i] == t[j]) dp[i][j] = dp[i + 1][j + 1] + 1;
            else dp[i][j] = max(dp[i + 1][j], dp[i][j + 1]);
    go(0, 0);
}
