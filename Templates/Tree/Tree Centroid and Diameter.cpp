// 樹重心: 刪掉後最大子樹最小的點, 最多 2 個 (相鄰), O(n)
// 每個子樹大小 <= n / 2. 呼叫 dfs_c(1, 0) 後看 cent
vector<int> g[MAXN], cent;
int n, sz[MAXN];
void dfs_c(int cur, int from) {
    sz[cur] = 1;
    int mx = 0;
    for(int nxt : g[cur]) if(nxt != from) {
        dfs_c(nxt, cur);
        sz[cur] += sz[nxt], mx = max(mx, sz[nxt]);
    }
    mx = max(mx, n - sz[cur]);
    if(mx * 2 <= n) cent.push_back(cur);
}
// 直徑: a = far(1), b = far(a), dis[b] 為直徑長, par 從 b 走回 a
// 有邊權時把 BFS 改成 DFS 累加 (樹上路徑唯一)
int dis[MAXN], par[MAXN];
int far(int s) {
    fill(dis, dis + n + 1, -1);
    queue<int> q;
    q.push(s), dis[s] = 0, par[s] = 0;
    int last = s;
    while(!q.empty()) {
        int cur = last = q.front(); q.pop();
        for(int nxt : g[cur]) if(dis[nxt] == -1) {
            dis[nxt] = dis[cur] + 1, par[nxt] = cur;
            q.push(nxt);
        }
    }
    return last;
}
