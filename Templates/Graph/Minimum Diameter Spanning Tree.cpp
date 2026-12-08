// 最小直徑生成樹, 0-based, 連通, 邊權 >= 0, O(n m + n^2 log n)
// 求絕對中心 (可在邊上), 從中心出發的最短路樹即為答案
// 直徑 = 2 * 中心的離心率. es: {u, v, w}, 回傳 {直徑, 樹邊編號}
pair<int, vector<int>> mdst(int n,
                           const vector<array<int, 3>> &es) {
    int m = es.size();
    vector<vector<pair<int, int>>> g(n); // {nxt, edge id}
    for(int i = 0; i < m; i++) {
        auto [u, v, w] = es[i];
        g[u].push_back({v, i}), g[v].push_back({u, i});
    }
    // 多源 dijkstra, 邊權乘 k
    auto dijk = [&](vector<int> &dis, vector<int> &pe,
                    int k) {
        using pii = pair<int, int>;
        priority_queue<pii, vector<pii>, greater<>> pq;
        for(int i = 0; i < n; i++)
            if(dis[i] < INF) pq.push({dis[i], i});
        while(!pq.empty()) {
            auto [dd, cur] = pq.top(); pq.pop();
            if(dd != dis[cur]) continue;
            for(auto [nxt, id] : g[cur]) {
                int nd = dd + k * es[id][2];
                if(nd >= dis[nxt]) continue;
                pe[nxt] = id, pq.push({dis[nxt] = nd, nxt});
            }
        }
    };
    vector<vector<int>> d(n, vector<int>(n, INF));
    vector<vector<int>> rk(n, vector<int>(n));
    vector<int> pe(n);
    for(int s = 0; s < n; s++) {
        d[s][s] = 0, dijk(d[s], pe, 1);
        iota(rk[s].begin(), rk[s].end(), 0);
        sort(rk[s].begin(), rk[s].end(),
             [&](int a, int b) { return d[s][a] < d[s][b]; });
    }
    // 中心在邊 ce 上距 cu 為 x2 / 2 處 (ce = -1: 就是點 cu)
    int best = INF, cu = -1, ce = -1, x2 = 0;
    for(int u = 0; u < n; u++) {
        int far = d[u][rk[u][n - 1]];
        if(2 * far < best) best = 2 * far, cu = u;
    }
    for(int i = 0; i < m; i++) {
        auto [u, v, w] = es[i];
        for(int p = n - 1, j = n - 2; j >= 0; j--) {
            int a = rk[u][j], b = rk[u][p];
            if(d[v][a] <= d[v][b]) continue;
            if(d[u][a] + d[v][b] + w < best)
                best = d[u][a] + d[v][b] + w, cu = u, ce = i,
                x2 = d[v][b] - d[u][a] + w;
            p = j;
        }
    }
    vector<int> dis(n, INF), res; pe.assign(n, -1);
    dis[cu] = x2;
    if(ce != -1) {
        int cv = es[ce][0] ^ es[ce][1] ^ cu;
        dis[cv] = 2 * es[ce][2] - x2, res.push_back(ce);
    }
    dijk(dis, pe, 2);
    for(int i = 0; i < n; i++)
        if(pe[i] != -1) res.push_back(pe[i]);
    return {best, res};
}
