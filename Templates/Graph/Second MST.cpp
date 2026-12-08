// 次小生成樹 (非嚴格, 可能等於 MST), 1-based, 需要 DSU
// 嚴格次小: 倍增時多維護次大值, 當路徑最大值 == w 時改用次大值
static constexpr int LOG = 20;
vector<pair<int, int>> t[MAXN];
int dep[MAXN], up[MAXN][LOG], mx[MAXN][LOG];
void dfs(int cur, int from, int w) {
    up[cur][0] = from, mx[cur][0] = w;
    for(int j = 1; j < LOG; j++) {
        int p = up[cur][j - 1];
        up[cur][j] = up[p][j - 1];
        mx[cur][j] = max(mx[cur][j - 1], mx[p][j - 1]);
    }
    for(auto [nxt, nw] : t[cur])
        if(nxt != from)
            dep[nxt] = dep[cur] + 1, dfs(nxt, cur, nw);
}
int path_max(int a, int b) {
    int res = -INF;
    if(dep[a] < dep[b]) swap(a, b);
    for(int j = LOG - 1; j >= 0; j--)
        if(dep[a] - (1 << j) >= dep[b])
            res = max(res, mx[a][j]), a = up[a][j];
    if(a == b) return res;
    for(int j = LOG - 1; j >= 0; j--)
        if(up[a][j] != up[b][j]) {
            res = max({res, mx[a][j], mx[b][j]});
            a = up[a][j], b = up[b][j];
        }
    return max({res, mx[a][0], mx[b][0]});
}
// es: {w, u, v}, 回傳 {MST, 次小}, 不存在為 -1
pair<int, int> second_mst(int n, vector<array<int, 3>> es) {
    sort(es.begin(), es.end());
    DSU dsu(n);
    int mst = 0, cnt = 0;
    vector<bool> used(es.size());
    for(int i = 0; i < (int)es.size(); i++) {
        auto [w, u, v] = es[i];
        if(!dsu.merge(u, v)) continue;
        mst += w, cnt++, used[i] = 1;
        t[u].push_back({v, w}), t[v].push_back({u, w});
    }
    if(cnt != n - 1) return {-1, -1};
    dfs(1, 1, -INF);
    int res = INF;
    for(int i = 0; i < (int)es.size(); i++) {
        auto [w, u, v] = es[i];
        if(!used[i] && u != v)
            res = min(res, mst - path_max(u, v) + w);
    }
    return {mst, res == INF ? -1 : res};
}
