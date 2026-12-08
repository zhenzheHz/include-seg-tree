// 割點 & 橋, 1-based, 可處理重邊 (用邊編號判父邊)
// 建圖: g[u].push_back({v, id}), g[v].push_back({u, id});
// for(i) if(!dfn[i]) dfs(i, -1);
vector<pair<int, int>> g[MAXN];
int dfn[MAXN], low[MAXN], timer;
bool is_ap[MAXN], is_bridge[MAXN]; // is_bridge 以邊編號索引
void dfs(int cur, int from_e) {
    dfn[cur] = low[cur] = ++timer;
    int child = 0;
    for(auto [nxt, id] : g[cur]) {
        if(id == from_e) continue;
        if(dfn[nxt])
            { low[cur] = min(low[cur], dfn[nxt]); continue; }
        dfs(nxt, id), child++;
        low[cur] = min(low[cur], low[nxt]);
        if(low[nxt] > dfn[cur]) is_bridge[id] = 1;
        if(low[nxt] >= dfn[cur] && from_e != -1)
            is_ap[cur] = 1;
    }
    if(from_e == -1 && child >= 2) is_ap[cur] = 1;
}
