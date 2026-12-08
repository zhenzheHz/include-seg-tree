vector<pair<int, int>> g[MAXN]; // {nxt, w}
int dis[MAXN];
void dijkstra(int s, int n) {
    fill(dis, dis + n + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<>> pq;
    pq.push({dis[s] = 0, s});
    while(!pq.empty()) {
        auto [d, cur] = pq.top(); pq.pop();
        if(d != dis[cur]) continue;
        for(auto [nxt, w] : g[cur])
            if(d + w < dis[nxt])
                pq.push({dis[nxt] = d + w, nxt});
    }
}
