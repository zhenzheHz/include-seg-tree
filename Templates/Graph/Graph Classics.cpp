// 圖 1-based, n 點, g[u] = {v, w}
vector<pair<int, int>> g[MAXN];
int n, dis[MAXN];
// 1. 分層圖 Dijkstra: 最多 K 次讓一條邊免費, s 到 t 的最短路
// 狀態多帶「用了幾次」: d[v][k], 點數變 n(K+1). O(m K log)
// 半價券 (CSES Flight Discount): K = 1, 用券那條改成 w / 2
// 其他「帶狀態的最短路」(油量、鑰匙、方向) 都是同一招
int layered(int s, int t, int K) {
    vector<vector<int>> d(n + 1, vector<int>(K + 1, INF));
    priority_queue<array<int, 3>, vector<array<int, 3>>,
                   greater<>> pq;
    pq.push({d[s][0] = 0, s, 0});
    while(!pq.empty()) {
        auto [dd, cur, k] = pq.top(); pq.pop();
        if(dd != d[cur][k]) continue;
        for(auto [nxt, w] : g[cur]) {
            if(dd + w < d[nxt][k])
                pq.push({d[nxt][k] = dd + w, nxt, k});
            if(k < K && dd < d[nxt][k + 1]) // 這條邊用掉一次免費
                pq.push({d[nxt][k + 1] = dd, nxt, k + 1});
        }
    }
    return *min_element(d[t].begin(), d[t].end());
}
// 2. 最短路計數 (CSES Investigation), 邊權 > 0, O(m log n)
// ways = 最短路條數 (mod), mn / mx = 最短路中最少 / 最多幾條邊
// cur 從 pq 拿出來時已確定, 拿它更新 nxt: 更短就覆蓋, 一樣長就合併
// 有 0 權邊時順序會錯: 先把 0 權邊縮點, 或對最短路 DAG 拓撲排序再做
int ways[MAXN], mn[MAXN], mx[MAXN];
void count_paths(int s) {
    fill(dis, dis + n + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<>> pq;
    pq.push({dis[s] = 0, s}), ways[s] = 1, mn[s] = mx[s] = 0;
    while(!pq.empty()) {
        auto [d, cur] = pq.top(); pq.pop();
        if(d != dis[cur]) continue;
        for(auto [nxt, w] : g[cur]) {
            if(d + w < dis[nxt]) {
                dis[nxt] = d + w, ways[nxt] = ways[cur];
                mn[nxt] = mn[cur] + 1, mx[nxt] = mx[cur] + 1;
                pq.push({dis[nxt], nxt});
            } else if(d + w == dis[nxt]) {
                ways[nxt] = (ways[nxt] + ways[cur]) % MOD;
                mn[nxt] = min(mn[nxt], mn[cur] + 1);
                mx[nxt] = max(mx[nxt], mx[cur] + 1);
            }
        }
    }
}
// 3. 找一個環並輸出點序列 (頭尾不重複), 沒有環回傳空, O(n + m)
// vis: 0 沒走過, 1 還在遞迴堆疊上, 2 做完
// 走到 vis = 1 的點 = 找到環
// 無向圖不能直接走回父親; 有重邊時改成記「從哪條邊來」
vector<int> adj[MAXN], cyc;
int vis[MAXN], par[MAXN];
bool dfs_cyc(int cur, bool directed) {
    vis[cur] = 1;
    for(int nxt : adj[cur]) {
        if(!directed && nxt == par[cur]) continue;
        if(vis[nxt] == 1) { // 環: nxt -> ... -> cur -> nxt
            for(int v = cur; v != nxt; v = par[v])
                cyc.push_back(v);
            cyc.push_back(nxt);
            reverse(cyc.begin(), cyc.end());
            return true;
        }
        if(!vis[nxt]) {
            par[nxt] = cur;
            if(dfs_cyc(nxt, directed)) return true;
        }
    }
    vis[cur] = 2;
    return false;
}
vector<int> find_cycle(bool directed) {
    fill(vis, vis + n + 1, 0), cyc.clear();
    for(int i = 1; i <= n; i++)
        if(!vis[i] && (par[i] = 0, dfs_cyc(i, directed)))
            break;
    return cyc;
}
