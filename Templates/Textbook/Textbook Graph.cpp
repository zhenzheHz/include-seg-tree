// 1. AOE 關鍵路徑 (0-based): DAG, 邊 = 活動 u -> v 花 w 天
// ee[v] 最早發生時間 (拓撲序取 max), le[v] 最晚 (反拓撲序取 min)
// 活動 (u, v, w) 的鬆弛 = le[v] - w - ee[u], 為 0 就是關鍵活動
// 回傳 {專案總時間, 關鍵活動的邊編號}; ord.size() < n 代表有環
pair<int, vector<int>> aoe(int n, const vector<array<int, 3>> &e) {
    vector<vector<pair<int, int>>> g(n);
    vector<int> indeg(n), ord, ee(n), crit;
    for(auto [u, v, w] : e) g[u].push_back({v, w}), indeg[v]++;
    for(int i = 0; i < n; i++) if(!indeg[i]) ord.push_back(i);
    for(int i = 0; i < (int)ord.size(); i++)
        for(auto [v, w] : g[ord[i]]) if(!--indeg[v]) ord.push_back(v);
    for(int u : ord)
        for(auto [v, w] : g[u]) ee[v] = max(ee[v], ee[u] + w);
    int T = *max_element(ee.begin(), ee.end());
    vector<int> le(n, T);
    for(int i = n - 1; i >= 0; i--)
        for(auto [v, w] : g[ord[i]])
            le[ord[i]] = min(le[ord[i]], le[v] - w);
    for(int i = 0; i < (int)e.size(); i++)
        if(ee[e[i][0]] + e[i][2] == le[e[i][1]]) crit.push_back(i);
    return {T, crit};
}
// 2. 穩定婚姻 (Gale-Shapley), O(n^2), 0-based
// pm[i] = 男 i 的偏好 (最喜歡的在前), pw[j] = 女 j 的偏好
// 男方求婚 -> 每個男生拿到所有穩定配對中最好的; 回傳 wife[i]
vector<int> gale_shapley(const vector<vector<int>> &pm,
                         const vector<vector<int>> &pw) {
    int n = pm.size();
    vector<vector<int>> rk(n, vector<int>(n));
    for(int j = 0; j < n; j++)
        for(int k = 0; k < n; k++) rk[j][pw[j][k]] = k;
    vector<int> wife(n, -1), husb(n, -1), nxt(n);
    queue<int> q;
    for(int i = 0; i < n; i++) q.push(i);
    while(!q.empty()) {
        int m = q.front(), w = pm[m][nxt[m]++];
        q.pop();
        if(husb[w] == -1) husb[w] = m, wife[m] = w;
        else if(rk[w][m] < rk[w][husb[w]]) {
            wife[husb[w]] = -1, q.push(husb[w]);
            husb[w] = m, wife[m] = w;
        } else q.push(m);
    }
    return wife;
}
// 3. 中國郵差 (無向連通圖, 0-based): 每條邊至少走一次的最短迴路
// = 邊權總和 + 把奇度點兩兩配對, 配對距離和的最小值
// 奇度點 k 個 (k <= 20 左右), 配對用 bitmask DP, O(n^3 + 2^k k)
int postman(int n, const vector<array<int, 3>> &e) { // {u, v, w}
    vector<vector<int>> d(n, vector<int>(n, INF));
    vector<int> deg(n), odd;
    int sum = 0;
    for(int i = 0; i < n; i++) d[i][i] = 0;
    for(auto [u, v, w] : e) {
        sum += w, deg[u]++, deg[v]++;
        d[u][v] = d[v][u] = min(d[u][v], w);
    }
    for(int k = 0; k < n; k++)
        for(int i = 0; i < n; i++)
            for(int j = 0; j < n; j++)
                if(d[i][k] < INF && d[k][j] < INF)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for(int i = 0; i < n; i++) if(deg[i] & 1) odd.push_back(i);
    int k = odd.size();
    vector<int> dp(1 << k, INF);
    dp[0] = 0;
    for(int s = 0; s < (1 << k); s++) {
        if(dp[s] == INF) continue;
        int i = 0;
        while(i < k && (s >> i & 1)) i++;
        if(i == k) continue;
        for(int j = i + 1; j < k; j++) if(!(s >> j & 1)) {
            int t = s | 1 << i | 1 << j;
            dp[t] = min(dp[t], dp[s] + d[odd[i]][odd[j]]);
        }
    }
    return sum + dp[(1 << k) - 1];
}
// 4. 色數 (n <= 20): 最少幾種顏色讓相鄰點不同色, O(2^n n)
// I[S] = S 中獨立集個數; k 色可行 <=> sum_S (-1)^(n-|S|) I[S]^k != 0
// 用 mod 質數算, 誤判機率極小. adj[i] = i 的鄰居 bitmask
int chromatic(int n, const vector<int> &adj) {
    if(n == 0) return 0;
    const int P = 1e9 + 7;
    vector<int> I(1 << n), pw(1 << n, 1);
    I[0] = 1;
    for(int s = 1; s < (1 << n); s++) {
        int v = __builtin_ctzll(s), t = s ^ (1 << v);
        I[s] = I[t] + I[t & ~adj[v]];
    }
    for(int k = 1;; k++) {
        int tot = 0;
        for(int s = 0; s < (1 << n); s++) {
            pw[s] = pw[s] * I[s] % P;
            int sg = (n - __builtin_popcountll(s)) & 1 ? -1 : 1;
            tot = (tot + sg * pw[s] + P) % P;
        }
        if(tot) return k;
    }
}
