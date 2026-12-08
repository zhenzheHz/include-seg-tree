// 最小費用最大流 (SPFA, 可有負邊但不可有負環), 0-based
// 回傳 {最大流, 最小費用}
struct MCMF {
    struct E { int to, cap, cost, rev; };
    vector<vector<E>> g;
    MCMF(int n) : g(n) {}
    void add(int u, int v, int cap, int cost) {
        g[u].push_back({v, cap, cost, (int)g[v].size()});
        g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
    }
    pair<int, int> run(int s, int t) {
        int n = g.size(), flow = 0, cost = 0;
        vector<int> dis(n), pv(n), pe(n); vector<bool> inq(n);
        while(true) {
            fill(dis.begin(), dis.end(), INF);
            queue<int> q; q.push(s), dis[s] = 0;
            while(!q.empty()) {
                int cur = q.front(); q.pop(); inq[cur] = 0;
                for(int i = 0; i < (int)g[cur].size(); i++) {
                    auto &e = g[cur][i];
                    int nd = dis[cur] + e.cost;
                    if(!e.cap || nd >= dis[e.to]) continue;
                    dis[e.to] = nd, pv[e.to] = cur;
                    pe[e.to] = i;
                    if(!inq[e.to])
                        inq[e.to] = 1, q.push(e.to);
                }
            }
            if(dis[t] == INF) break;
            int f = INF;
            for(int v = t; v != s; v = pv[v])
                f = min(f, g[pv[v]][pe[v]].cap);
            for(int v = t; v != s; v = pv[v]) {
                auto &e = g[pv[v]][pe[v]];
                e.cap -= f, g[v][e.rev].cap += f;
            }
            flow += f, cost += f * dis[t];
        }
        return {flow, cost};
    }
};
