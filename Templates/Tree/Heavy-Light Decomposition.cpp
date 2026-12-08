// 樹鏈剖分: 點權單點修改, 路徑最大值. 1-based
// dfs1(1, 0), dfs2(1, 1), for(i) upd(dfn[i], val[i]);
// 子樹 u 對應 [dfn[u], dfn[u] + sz[u] - 1]
int n, timer, sg[MAXN * 2];
vector<int> g[MAXN];
int sz[MAXN], hv[MAXN], dep[MAXN];
int pa[MAXN], head[MAXN], dfn[MAXN];
void upd(int p, int v) {
    for(sg[p += n] = v; p >>= 1; )
        sg[p] = max(sg[p << 1], sg[p << 1 | 1]);
}
int qry(int l, int r) { // [l, r], 0-based
    int res = -INF;
    for(l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
        if(l & 1) res = max(res, sg[l++]);
        if(r & 1) res = max(res, sg[--r]);
    }
    return res;
}
void dfs1(int cur, int from) {
    sz[cur] = 1, pa[cur] = from, hv[cur] = 0;
    dep[cur] = dep[from] + 1;
    for(int nxt : g[cur]) if(nxt != from) {
        dfs1(nxt, cur), sz[cur] += sz[nxt];
        if(sz[nxt] > sz[hv[cur]]) hv[cur] = nxt;
    }
}
void dfs2(int cur, int top) {
    dfn[cur] = timer++, head[cur] = top;
    if(hv[cur]) dfs2(hv[cur], top);
    for(int nxt : g[cur])
        if(nxt != pa[cur] && nxt != hv[cur]) dfs2(nxt, nxt);
}
int path_max(int a, int b) {
    int res = -INF;
    while(head[a] != head[b]) {
        if(dep[head[a]] < dep[head[b]]) swap(a, b);
        res = max(res, qry(dfn[head[a]], dfn[a]));
        a = pa[head[a]];
    }
    if(dep[a] > dep[b]) swap(a, b);
    return max(res, qry(dfn[a], dfn[b])); // a 為 LCA
}
