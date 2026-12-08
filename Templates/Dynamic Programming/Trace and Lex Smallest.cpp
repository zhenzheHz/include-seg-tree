// 還原答案: 轉移時記 from (例 Dijkstra 更新時 from[nxt] = cur),
// 或事後從 dp 值反推是哪個轉移成立
// 字典序最小的解: dp 定義成「後綴」(從 i 到結尾的最佳值),
// 再從前往後, 每步選最小的、且能維持最佳值的選擇
// 1. 0/1 背包 (容量 W) 最大價值, 字典序最小的物品編號 (需 v[i] > 0)
using vi = vector<int>;
vi knap_lex(int n, int W, vi &w, vi &v) {
    vector<vi> dp(n + 1, vi(W + 1, 0)); // 只用 i.. 的物品
    for(int i = n - 1; i >= 0; i--)
        for(int j = 0; j <= W; j++) {
            dp[i][j] = dp[i + 1][j];
            if(j >= w[i])
                dp[i][j] = max(dp[i][j],
                               dp[i + 1][j - w[i]] + v[i]);
        }
    vector<int> res;
    for(int i = 0, j = W; i < n; i++)
        if(j >= w[i] &&
           dp[i][j] == dp[i + 1][j - w[i]] + v[i])
            res.push_back(i), j -= w[i];
    return res;
}
// 2. 字典序最小的 LCS (小寫字母), O(nm + 26(n + m))
string lcs_lex(const string &s, const string &t) {
    int n = s.size(), m = t.size();
    vector<vi> dp(n + 1, vi(m + 1, 0)); // 後綴 LCS
    for(int i = n - 1; i >= 0; i--)
        for(int j = m - 1; j >= 0; j--)
            dp[i][j] = s[i] == t[j]
                ? dp[i + 1][j + 1] + 1
                : max(dp[i + 1][j], dp[i][j + 1]);
    // ns[i][c] = s 中 >= i 的第一個 c
    vector<array<int, 26>> ns(n + 1), nt(m + 1);
    ns[n].fill(n), nt[m].fill(m);
    for(int i = n - 1; i >= 0; i--)
        ns[i] = ns[i + 1], ns[i][s[i] - 'a'] = i;
    for(int j = m - 1; j >= 0; j--)
        nt[j] = nt[j + 1], nt[j][t[j] - 'a'] = j;
    string res;
    for(int i = 0, j = 0, c; dp[i][j] > 0; res += 'a' + c) {
        for(c = 0; c < 26; c++) {
            int x = ns[i][c], y = nt[j][c];
            if(x < n && y < m &&
               dp[x + 1][y + 1] + 1 == dp[i][j]) break;
        }
        i = ns[i][c] + 1, j = nt[j][c] + 1;
    }
    return res;
}
// 3. 無權無向圖 s 到 t 的最短路中, 點序列字典序最小的一條, O(n + m)
// 從 t 做 BFS 得 dt (有向圖用反圖), 再從 s 出發,
// 每步走到 dt 少 1 的鄰居中編號最小的
// 邊上有字母、求字串最小: 改成一層一層走, 每層只留最小字母的點
vector<int> g[MAXN];
int dt[MAXN];
vector<int> lex_path(int n, int s, int t) { // 不連通回傳空
    fill(dt, dt + n + 1, -1);
    queue<int> q;
    q.push(t), dt[t] = 0;
    while(!q.empty()) {
        int cur = q.front(); q.pop();
        for(int nxt : g[cur]) if(dt[nxt] == -1)
            dt[nxt] = dt[cur] + 1, q.push(nxt);
    }
    if(dt[s] == -1) return {};
    vector<int> p{s};
    for(int cur = s; cur != t; ) {
        int best = INF;
        for(int nxt : g[cur])
            if(dt[nxt] == dt[cur] - 1) best = min(best, nxt);
        p.push_back(cur = best);
    }
    return p;
}
