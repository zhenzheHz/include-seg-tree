// O(V^2 E), 單位容量 O(E min(V^(2/3), E^(1/2)))
// 二分圖 O(E sqrt V)
// 最小割: flow 之後 lv[x] >= 0 的點在 S 側
struct Dinic {
    struct E { int to, cap, rev; };
    vector<vector<E>> g; vector<int> lv, it;
    Dinic(int n) : g(n), lv(n), it(n) {}
    // 無向邊: add(u, v, c), add(v, u, c)
    void add(int u, int v, int c) {
        if(u == v) return;
        g[u].push_back({v, c, (int)g[v].size()});
        g[v].push_back({u, 0, (int)g[u].size() - 1});
    }
    bool bfs(int s, int t) {
        fill(lv.begin(), lv.end(), -1);
        queue<int> q; q.push(s), lv[s] = 0;
        while(!q.empty()) {
            int cur = q.front(); q.pop();
            for(auto &e : g[cur]) if(e.cap && lv[e.to] < 0)
                lv[e.to] = lv[cur] + 1, q.push(e.to);
        }
        return lv[t] >= 0;
    }
    int dfs(int cur, int t, int f) {
        if(cur == t) return f;
        for(int &i = it[cur]; i < (int)g[cur].size(); i++) {
            E &e = g[cur][i];
            if(e.cap && lv[e.to] == lv[cur] + 1) {
                int d = dfs(e.to, t, min(f, e.cap));
                if(!d) continue;
                e.cap -= d, g[e.to][e.rev].cap += d;
                return d;
            }
        }
        return 0;
    }
    int flow(int s, int t) {
        int res = 0, d;
        while(bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while((d = dfs(s, t, INF))) res += d;
        }
        return res;
    }
};
