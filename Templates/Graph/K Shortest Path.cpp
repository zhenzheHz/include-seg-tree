// k 短路 (路徑可重複點), 0-based, 邊權 >= 0
// O((n + m) log m + k log k)
// g: 正圖 {nxt, w}, rg: 反圖; 回傳由小到大前 k 短 (不足 k 條則較少)
struct Node { int32_t l, r, d; int key, to; }; // 可持久化左偏樹
vector<Node> hp = {{0, 0, 0, 0, 0}};
int meld(int a, int b) {
    if(!a || !b) return a | b;
    if(hp[a].key > hp[b].key) swap(a, b);
    int c = hp.size(); hp.push_back(hp[a]);
    int r = meld(hp[c].r, b); hp[c].r = r;
    if(hp[hp[c].l].d < hp[hp[c].r].d) swap(hp[c].l, hp[c].r);
    hp[c].d = hp[hp[c].r].d + 1;
    return c;
}
vector<pair<int, int>> g[MAXN], rg[MAXN];
int dis[MAXN], par[MAXN], h[MAXN];
vector<int> ksp(int n, int s, int t, int k) {
    fill(dis, dis + n, INF), fill(par, par + n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<>> pq;
    pq.push({dis[t] = 0, t});
    vector<int> ord;
    while(!pq.empty()) {
        auto [d, cur] = pq.top(); pq.pop();
        if(d != dis[cur]) continue;
        ord.push_back(cur);
        for(auto [nxt, w] : rg[cur])
            if(d + w < dis[nxt]) {
                dis[nxt] = d + w, par[nxt] = cur;
                pq.push({dis[nxt], nxt});
            }
    }
    if(dis[s] == INF) return {};
    for(int cur : ord) { // 沿最短路樹由 t 往外, 繼承父親的堆
        h[cur] = par[cur] == -1 ? 0 : h[par[cur]];
        bool skip = 1;
        for(auto [nxt, w] : g[cur]) {
            if(dis[nxt] == INF) continue;
            int key = dis[nxt] + w - dis[cur];
            if(skip && nxt == par[cur] && key == 0) {
                skip = 0;
                continue;
            }
            hp.push_back({0, 0, 1, key, nxt});
            h[cur] = meld(h[cur], (int)hp.size() - 1);
        }
    }
    vector<int> res = {dis[s]};
    if(h[s]) pq.push({dis[s] + hp[h[s]].key, h[s]});
    while(!pq.empty() && (int)res.size() < k) {
        auto [d, x] = pq.top(); pq.pop();
        res.push_back(d);
        for(int c : {hp[x].l, hp[x].r})
            if(c) pq.push({d - hp[x].key + hp[c].key, c});
        int y = h[hp[x].to];
        if(y) pq.push({d + hp[y].key, y});
    }
    return res;
}
