// 二分圖判定 (BFS 染色), col[i] = 0/1, 1-based, O(n + m)
// 回傳 false 表示有奇環 (不是二分圖)
vector<int> g[MAXN];
int col[MAXN];
bool bipartite(int n) {
    fill(col, col + n + 1, -1);
    for(int s = 1; s <= n; s++) if(col[s] == -1) {
        queue<int> q;
        q.push(s), col[s] = 0;
        while(!q.empty()) {
            int cur = q.front(); q.pop();
            for(int nxt : g[cur]) {
                if(col[nxt] == -1)
                    col[nxt] = col[cur] ^ 1, q.push(nxt);
                else if(col[nxt] == col[cur]) return false;
            }
        }
    }
    return true;
}
