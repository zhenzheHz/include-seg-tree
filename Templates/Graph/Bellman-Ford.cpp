// Bellman-Ford O(nm), 可處理負權, 點 1..n, 邊 es = {u, v, w}
// 1. 最短路: dis[v] = -INF 表示可以無限小 (經過可達的負環)
//    求最長路 (CSES High Score): 邊權取負, 答案再取負
int n, dis[MAXN], par[MAXN];
struct E { int u, v, w; };
vector<E> es;
void bellman(int s) {
    fill(dis + 1, dis + n + 1, INF), dis[s] = 0;
    for(int i = 1; i < n; i++)
        for(auto [u, v, w] : es)
            if(dis[u] < INF)
                dis[v] = max(-INF, min(dis[v], dis[u] + w));
    for(int i = 0; i < n; i++) // 再跑 n 輪, 還能變小的都是 -INF
        for(auto [u, v, w] : es)
            if(dis[u] < INF && dis[u] + w < dis[v])
                dis[v] = -INF; // dis[u] = -INF 也會成立
}
// 2. 找任一負環並依序輸出 (CSES Cycle Finding), 沒有回傳空
//    dis 全設 0 等於加超級源點, 能找到圖上任何地方的負環
vector<int> neg_cycle() {
    fill(dis + 1, dis + n + 1, 0);
    int x = 0;
    for(int i = 0; i < n; i++) {
        x = 0;
        for(auto [u, v, w] : es) if(dis[u] + w < dis[v])
            dis[v] = dis[u] + w, par[v] = u, x = v;
    }
    if(!x) return {};
    for(int i = 0; i < n; i++) x = par[x]; // 走 n 步必在環上
    vector<int> cyc = {x};
    for(int y = par[x]; y != x; y = par[y]) cyc.push_back(y);
    reverse(cyc.begin(), cyc.end());
    return cyc; // cyc[0] -> cyc[1] -> ... -> cyc[0]
}
