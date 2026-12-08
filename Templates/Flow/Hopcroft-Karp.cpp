// 二分圖最大匹配 O(E sqrt V), 左 1..n, 右 1..m
// ml[u] / mr[v] 為配對對象 (0 = 未配)
struct HopcroftKarp {
    int n, m; vector<vector<int>> g; vector<int> ml, mr, dis;
    HopcroftKarp(int n, int m)
        : n(n), m(m), g(n + 1), ml(n + 1), mr(m + 1),
          dis(n + 1) {}
    void add(int u, int v) { g[u].push_back(v); }
    bool bfs() {
        queue<int> q; bool ok = 0;
        for(int u = 1; u <= n; u++) {
            if(!ml[u]) dis[u] = 0, q.push(u);
            else dis[u] = INF;
        }
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(int v : g[u]) {
                if(!mr[v]) ok = 1;
                else if(dis[mr[v]] == INF)
                    dis[mr[v]] = dis[u] + 1, q.push(mr[v]);
            }
        }
        return ok;
    }
    bool dfs(int u) {
        for(int v : g[u])
            if(!mr[v] ||
               (dis[mr[v]] == dis[u] + 1 && dfs(mr[v])))
                return ml[u] = v, mr[v] = u, true;
        dis[u] = INF;
        return false;
    }
    int match() {
        int res = 0;
        while(bfs())
            for(int u = 1; u <= n; u++)
                if(!ml[u] && dfs(u)) res++;
        return res;
    }
};
