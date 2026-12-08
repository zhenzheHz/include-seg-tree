// 倍增 LCA / 第 k 祖先 / 路徑第 k 點
// dfs(root, root) (根的祖先設為自己)
static constexpr int LOG = 20; // 2^LOG > n
vector<int> g[MAXN];
int up[MAXN][LOG], dep[MAXN];
void dfs(int cur, int from) {
    up[cur][0] = from;
    for(int j = 1; j < LOG; j++)
        up[cur][j] = up[up[cur][j - 1]][j - 1];
    for(int nxt : g[cur])
        if(nxt != from)
            dep[nxt] = dep[cur] + 1, dfs(nxt, cur);
}
int jump(int u, int k) { // 往上 k 步 (超過則停在根)
    for(int j = 0; j < LOG; j++) if(k >> j & 1) u = up[u][j];
    return u;
}
int lca(int a, int b) {
    if(dep[a] < dep[b]) swap(a, b);
    a = jump(a, dep[a] - dep[b]);
    if(a == b) return a;
    for(int j = LOG - 1; j >= 0; j--)
        if(up[a][j] != up[b][j]) a = up[a][j], b = up[b][j];
    return up[a][0];
}
// s->t 路徑上第 k 個點 (s 為第 0 個), 超出回傳 -1
int kth_on_path(int s, int t, int k) {
    int c = lca(s, t);
    int ds = dep[s] - dep[c], dt = dep[t] - dep[c];
    if(k > ds + dt) return -1;
    return k <= ds ? jump(s, k) : jump(t, ds + dt - k);
}
